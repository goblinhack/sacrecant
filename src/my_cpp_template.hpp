//
// Copyright goblinhack@gmail.com
//

#ifndef MY_CPP_TEMPLATE_HPP
#define MY_CPP_TEMPLATE_HPP

#include "my_random.hpp"
#include <map>
#include <stdlib.h>

template < class T, template < typename ELEM, typename ALLOC = std::allocator< ELEM > > class C >

[[nodiscard]] auto contains(C< T > *c, T t) -> bool
{
  typename C< T >::iterator i = c->begin();

  while (i != c->end()) {
    if (*i == t) {
      return true;
    }
    i++;
  }
  return false;
}

template < class T, template < typename ELEM, typename ALLOC = std::allocator< ELEM > > class C >

void push_back_if_unique(C< T > &c, const T &d)
{
  auto so = c.begin();
  auto eo = c.end();

  while (so != eo) {
    T t = *so;

    if (t == d) {
      return;
    }
    so++;
  }
  c.push_back(d);
}

template < class T, template < typename ELEM, typename ALLOC = std::allocator< ELEM > > class C > auto pcg_rand_one_of(C< T > &c) -> T
{
  auto so = c.begin();
  auto eo = c.end();

  size_t const sz = static_cast< size_t >(eo - so);
  if (! sz) {
    return T {}; // do not dereference end() of an empty container
  }

  return *(so + static_cast< std::ptrdiff_t >(PCG_RAND() % sz));
}

template < class T, template < typename ELEM, typename ALLOC = std::allocator< ELEM > > class C > auto rand_one_of(C< T > &c) -> T
{
  auto so = c.begin();
  auto eo = c.end();

  size_t const sz = static_cast< size_t >(eo - so);
  if (! sz) {
    return T {}; // do not dereference end() of an empty container
  }

  return *(so + (static_cast< long >(static_cast< size_t >(rand()) % sz)));
}

#endif
