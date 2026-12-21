
#ifndef C_PLUS_PLUS_SERIALIZER
#define C_PLUS_PLUS_SERIALIZER
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#undef DEBUG_C_PLUS_PLUS_SERIALIZER

//
// 64 bits for serializing is a bit overkill for serializing, so use int
//
#ifdef USE_SIZE_T
typedef size_t my_size_t;
#else
using my_size_t = int;
#endif

template < typename TYPE > struct Bits {
  TYPE t;
};

template < typename TYPE > static inline auto bits(TYPE &t) -> Bits< TYPE & > { return Bits< TYPE & > {t}; }

template < typename TYPE > static inline auto bits(const TYPE &t) -> Bits< const TYPE & > { return Bits< const TYPE & > {t}; }

////////////////////////////////////////////////////////////////////////////
// Read/write POD types
////////////////////////////////////////////////////////////////////////////
template < typename TYPE > static inline auto operator>>(std::istream &in, Bits< TYPE & > b) -> std::istream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "read " << sizeof(TYPE) << " bytes" << std::endl;
#endif
  return in.read(reinterpret_cast< char * >(&b.t), sizeof(TYPE));
}

template < typename TYPE > static inline auto operator<<(std::ostream &out, Bits< TYPE & > const b) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write " << sizeof(TYPE) << " bytes" << std::endl;
#endif
  // reinterpret_cast is for pointer conversion
  // static_cast is for compatible pointer conversion
  return out.write(reinterpret_cast< const char * >(&(b.t)), sizeof(TYPE));
}

////////////////////////////////////////////////////////////////////////////
// Read/write std::string
////////////////////////////////////////////////////////////////////////////
static inline auto operator>>(std::istream &in, Bits< std::string & > v) -> std::istream &
{
  my_size_t sz = 0;
  in >> bits(sz);
  if (in && (sz < 0)) {
    in.setstate(std::ios::failbit);
    return in;
  }
  if (in && (sz != 0)) {
    //
    // Do not trust the size to allocate up front; a corrupt or truncated file could ask for gigabytes. Read in
    // chunks so we can never use more memory than there is data in the stream.
    //
    std::string result;
    char        chunk[ 4096 ];
    my_size_t   remaining = sz;
    while ((remaining > 0) && in) {
      auto const want
          = (static_cast< std::streamsize >((std::cmp_less(remaining, sizeof(chunk)))) != 0) ? static_cast< size_t >(remaining) : sizeof(chunk);
      in.read(chunk, want);
      auto const got = in.gcount();
      result.append(chunk, static_cast< size_t >(got));
      remaining -= static_cast< my_size_t >(want);
    }
    if (in) {
      v.t = std::move(result);
    }
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
    std::cout << "read '" << v.t << "'" << std::endl;
#endif
  }

  return in;
}

static inline auto operator<<(std::ostream &out, Bits< const std::string & > const v) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write const '" << v.t << "'" << std::endl;
#endif
  auto sz = static_cast< my_size_t >(v.t.size());
  return out << bits(sz) << v.t;
}

static inline auto operator<<(std::ostream &out, Bits< std::string & > const v) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write '" << v.t << "'" << std::endl;
#endif
  auto sz = static_cast< my_size_t >(v.t.size());
  return out << bits(sz) << v.t;
}

////////////////////////////////////////////////////////////////////////////
// Read/write char
////////////////////////////////////////////////////////////////////////////
static inline auto operator>>(std::istream &in, Bits< char & > v) -> std::istream &
{
  if (sizeof(char) == 4) {
    uint8_t _a = 0;
    uint8_t _b = 0;
    uint8_t _c = 0;
    uint8_t _d = 0;
    in >> bits(_a);
    in >> bits(_b);
    in >> bits(_c);
    in >> bits(_d);
    v.t = static_cast< char >((_a << 24) | (_b << 16) | (_c << 8) | _d);
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
    std::cout << "read '" << _a << "'" << std::endl;
    std::cout << "read '" << _b << "'" << std::endl;
    std::cout << "read '" << _c << "'" << std::endl;
    std::cout << "read '" << _d << "'" << std::endl;
#endif
  } else if (sizeof(char) == 2) {
    uint8_t _a = 0;
    uint8_t _b = 0;
    in >> bits(_a);
    in >> bits(_b);
    v.t = static_cast< char >((_a << 8) | _b);
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
    std::cout << "read '" << _a << "'" << std::endl;
    std::cout << "read '" << _b << "'" << std::endl;
#endif
  } else if (sizeof(char) == 1) {
    in.read((&v.t), 1);
  } else {
    static_assert(sizeof(char) <= 4, "char is greater that 32 bit");
  }

  return in;
}

static inline auto operator<<(std::ostream &out, Bits< const char & > const v) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write const '" << v.t << "'" << std::endl;
#endif
  if (sizeof(char) == 4) {
    uint8_t _a = 0;
    uint8_t _b = 0;
    uint8_t _c = 0;
    uint8_t _d = 0;
    _a         = static_cast< uint8_t >((static_cast< unsigned int >(v.t) & (0xff000000)) >> 24);
    out << bits(_a);
    _b = static_cast< uint8_t >((v.t & (0x00ff0000)) >> 16);
    out << bits(_b);
    _c = static_cast< uint8_t >((v.t & (0x0000ff00)) >> 8);
    out << bits(_c);
    _d = static_cast< uint8_t >((v.t & (0x000000ff)) >> 0);
    out << bits(_d);
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
    std::cout << "write '" << _a << "'" << std::endl;
    std::cout << "write '" << _b << "'" << std::endl;
    std::cout << "write '" << _c << "'" << std::endl;
    std::cout << "write '" << _d << "'" << std::endl;
#endif
  } else if (sizeof(char) == 2) {
    uint8_t _a = 0;
    uint8_t _b = 0;
    _a         = static_cast< uint8_t >((v.t & (0xff00)) >> 8);
    out << bits(_a);
    _b = static_cast< uint8_t >((v.t & (0x00ff)) >> 0);
    out << bits(_b);
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
    std::cout << "write '" << _a << "'" << std::endl;
    std::cout << "write '" << _b << "'" << std::endl;
#endif
  } else if (sizeof(char) == 1) {
    out.write((&v.t), 1);
  } else {
    static_assert(sizeof(char) <= 4, "char is greater that 32 bit");
  }
  return out;
}

static inline auto operator<<(std::ostream &out, Bits< char & > const v) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write const '" << v.t << "'" << std::endl;
#endif
  if (sizeof(char) == 4) {
    uint8_t _a = 0;
    uint8_t _b = 0;
    uint8_t _c = 0;
    uint8_t _d = 0;
    _a         = static_cast< uint8_t >((static_cast< unsigned int >(v.t) & (0xff000000)) >> 24);
    out << bits(_a);
    _b = static_cast< uint8_t >((v.t & (0x00ff0000)) >> 16);
    out << bits(_b);
    _c = static_cast< uint8_t >((v.t & (0x0000ff00)) >> 8);
    out << bits(_c);
    _d = static_cast< uint8_t >((v.t & (0x000000ff)) >> 0);
    out << bits(_d);
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
    std::cout << "write '" << _a << "'" << std::endl;
    std::cout << "write '" << _b << "'" << std::endl;
    std::cout << "write '" << _c << "'" << std::endl;
    std::cout << "write '" << _d << "'" << std::endl;
#endif
  } else if (sizeof(char) == 2) {
    uint8_t _a = 0;
    uint8_t _b = 0;
    _a         = static_cast< uint8_t >((v.t & (0xff00)) >> 8);
    out << bits(_a);
    _b = static_cast< uint8_t >((v.t & (0x00ff)) >> 0);
    out << bits(_b);
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
    std::cout << "write '" << _a << "'" << std::endl;
    std::cout << "write '" << _b << "'" << std::endl;
#endif
  } else if (sizeof(char) == 1) {
    out.write(reinterpret_cast< const char * >(&v.t), 1);
  } else {
    static_assert(sizeof(char) <= 4, "char is greater that 32 bit");
  }
  return out;
}

////////////////////////////////////////////////////////////////////////////
// Read/write simple container
////////////////////////////////////////////////////////////////////////////
template < class T, template < typename ELEM, typename ALLOC = std::allocator< ELEM > > class C >
static inline auto operator<<(std::ostream &out, Bits< C< T > & > const v) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write container<T> " << v.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = v.t.size();
  out << bits(sz);
  for (auto i : v.t) {
    out << bits(i);
  }
  return out;
}

template < class T, template < typename ELEM, typename ALLOC = std::allocator< ELEM > > class C >
static inline auto operator<<(std::ostream &out, Bits< const C< T > & > const v) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write container<const T> " << v.t.size() << " elems" << std::endl;
#endif
  auto sz = static_cast< my_size_t >(v.t.size());
  out << bits(sz);
  for (auto i : v.t) {
    out << bits(i);
  }
  return out;
}

template < class T, template < typename ELEM, typename ALLOC = std::allocator< ELEM > > class C >
static inline auto operator>>(std::istream &in, Bits< C< T > & > v) -> std::istream &
{
  my_size_t sz = 0;
  in >> bits(sz);
  if (in && (sz < 0)) {
    in.setstate(std::ios::failbit);
    return in;
  }
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "read container<T> " << sz << " elems" << std::endl;
#endif
  if (in && sz) {
    while (sz--) {
      T s {};
      in >> bits(s);
      //
      // Stop on a short read, else a bad size in a corrupt file has us adding millions of junk elements.
      //
      if (! in) {
        break;
      }
      v.t.push_back(s);
    }
  }

  return in;
}

////////////////////////////////////////////////////////////////////////////
// Read/write std::array
////////////////////////////////////////////////////////////////////////////
template < class T, std::size_t N, template < typename ELEM, std::size_t > class C >
static inline auto operator<<(std::ostream &out, Bits< C< T, N > & > const v) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write array container<T> " << v.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = v.t.size();
  out << bits(sz);
  for (auto i : v.t) {
    out << bits(i);
  }
  return out;
}

template < class T, std::size_t N, template < typename ELEM, std::size_t > class C >
static inline auto operator<<(std::ostream &out, Bits< const C< T, N > & > const v) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write array container<const T> " << v.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = v.t.size();
  out << bits(sz);
  for (auto i : v.t) {
    out << bits(i);
  }
  return out;
}

template < class T, std::size_t N, template < typename ELEM, std::size_t > class C >
static inline auto operator>>(std::istream &in, Bits< C< T, N > & > v) -> std::istream &
{
  my_size_t sz = 0;
  in >> bits(sz);
  if (in && (sz < 0)) {
    in.setstate(std::ios::failbit);
    return in;
  }
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "read array container<T> " << sz << " elems" << std::endl;
#endif
  if (in && (static_cast< std::size_t >(sz) > N)) {
    in.setstate(std::ios::failbit);
    return in;
  }
  if (in && sz) {
    for (auto n = 0; n < sz; n++) {
      T s {};
      in >> bits(s);
      if (! in) {
        break;
      }
      v.t[ n ] = s;
    }
  }

  return in;
}

////////////////////////////////////////////////////////////////////////////
// Read/write map
////////////////////////////////////////////////////////////////////////////

template < template < class K, class V, class Compare = std::less< K >, class Alloc = std::allocator< std::pair< const K, V > > > class M,
           class K, class V >

static inline auto operator<<(std::ostream &out, Bits< M< K, V > & > const m) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write map<K,V> " << m.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = m.t.size();
  out << bits(sz);
  for (auto i : m.t) {
    out << bits(i.first) << bits(i.second);
  }
  return out;
}

template < template < class K, class V, class Compare = std::less< K >, class Alloc = std::allocator< std::pair< const K, V > > > class M,
           class K, class V >

static inline auto operator<<(std::ostream &out, Bits< M< K, const V > & > const m) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write map<K,const V> " << m.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = m.t.size();
  out << bits(sz);
  for (auto i : m.t) {
    out << bits(i.first) << bits(i.second);
  }
  return out;
}

template < template < class K, class V, class Compare = std::less< K >, class Alloc = std::allocator< std::pair< const K, V > > > class M,
           class K, class V >

static inline auto operator>>(std::istream &in, Bits< M< K, V > & > m) -> std::istream &
{
  my_size_t sz = 0;
  in >> bits(sz);
  if (in && (sz < 0)) {
    in.setstate(std::ios::failbit);
    return in;
  }
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "read map<K,V> " << sz << " elems" << std::endl;
#endif
  if (in && sz) {
    while (sz--) {
      K k {};
      V v {};
      in >> bits(k) >> bits(v);
      if (! in) {
        break;
      }
      m.t.insert(std::make_pair(k, v));
    }
  }

  return in;
}

////////////////////////////////////////////////////////////////////////////
// Read/write unordered_map
////////////////////////////////////////////////////////////////////////////

template < template < class K, class T, class Hash = std::hash< K >, class Pred = std::equal_to< K >,
                      class Alloc = std::allocator< std::pair< const K, T > > > class M,
           class K, class V >

static inline auto operator<<(std::ostream &out, Bits< M< K, V > & > const m) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write unordered_map<K,V> " << m.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = m.t.size();
  out << bits(sz);
  for (auto i : m.t) {
    out << bits(i.first) << bits(i.second);
  }
  return out;
}

template < template < class K, class T, class Hash = std::hash< K >, class Pred = std::equal_to< K >,
                      class Alloc = std::allocator< std::pair< const K, T > > > class M,
           class K, class V >

static inline auto operator<<(std::ostream &out, Bits< M< K, const V > & > const m) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write unordered_map<K,const V> " << m.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = m.t.size();
  out << bits(sz);
  for (auto i : m.t) {
    out << bits(i.first) << bits(i.second);
  }
  return out;
}

template < template < class K, class T, class Hash = std::hash< K >, class Pred = std::equal_to< K >,
                      class Alloc = std::allocator< std::pair< const K, T > > > class M,
           class K, class V >

static inline auto operator>>(std::istream &in, Bits< M< K, V > & > m) -> std::istream &
{
  my_size_t sz = 0;
  in >> bits(sz);
  if (in && (sz < 0)) {
    in.setstate(std::ios::failbit);
    return in;
  }
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "read unordered_map<K,V> " << sz << " elems" << std::endl;
#endif
  if (in && sz) {
    while (sz--) {
      K k {};
      V v {};
      in >> bits(k) >> bits(v);
      if (! in) {
        break;
      }
      m.t.insert(std::make_pair(k, v));
    }
  }

  return in;
}

////////////////////////////////////////////////////////////////////////////
// Read/write set
////////////////////////////////////////////////////////////////////////////

template < template < class K, class Compare = std::less< K >, class Allocator = std::allocator< K > > class M, class K >

static inline auto operator<<(std::ostream &out, Bits< M< K > & > const m) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write set<K> " << m.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = m.t.size();
  out << bits(sz);
  for (auto i : m.t) {
    out << bits(i);
  }
  return out;
}

template < template < class K, class Compare = std::less< const K >, class Allocator = std::allocator< const K > > class M, class K >

static inline auto operator<<(std::ostream &out, Bits< M< K > & > const m) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write set<K> " << m.t.size() << " elems" << std::endl;
#endif
  my_size_t sz = m.t.size();
  out << bits(sz);
  for (auto i : m.t) {
    out << bits(i);
  }
  return out;
}

template < template < class K, class Compare = std::less< K >, class Allocator = std::allocator< K > > class M, class K >

static inline auto operator>>(std::istream &in, Bits< M< K > & > m) -> std::istream &
{
  my_size_t sz = 0;
  in >> bits(sz);
  if (in && (sz < 0)) {
    in.setstate(std::ios::failbit);
    return in;
  }
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "read set<K> " << sz << " elems" << std::endl;
#endif
  if (in && sz) {
    while (sz--) {
      K k {};
      in >> bits(k);
      if (! in) {
        break;
      }
      m.t.insert(k);
    }
  }

  return in;
}

////////////////////////////////////////////////////////////////////////////
// Read/write pair
////////////////////////////////////////////////////////////////////////////

template < typename K, typename V > static inline auto operator<<(std::ostream &out, Bits< std::pair< K, V > & > const wrapped) -> std::ostream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "read pair<K,V>" << std::endl;
#endif
  out << bits(wrapped.t.first);
  out << bits(wrapped.t.second);
  return out;
}

template < typename K, typename V > static inline auto operator>>(std::istream &in, Bits< std::pair< K, V > & > wrapped) -> std::istream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "write pair<K,V>" << std::endl;
#endif
  in >> bits(wrapped.t.first);
  in >> bits(wrapped.t.second);
  return in;
}

template < typename K, typename V > static inline auto operator>>(std::istream &in, Bits< const std::pair< K, V > & > wrapped) -> std::istream &
{
#ifdef DEBUG_C_PLUS_PLUS_SERIALIZER
  std::cout << "const write pair<K,V>" << std::endl;
#endif
  in >> bits(wrapped.t.first);
  in >> bits(wrapped.t.second);
  return in;
}
#endif /* C_PLUS_PLUS_SERIALIZER */
