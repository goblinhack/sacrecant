//
// Copyright goblinhack@gmail.com
//

#include "my_font.hpp"
#include "my_main.hpp"
#include "my_sdl_proto.hpp"

#include <SDL_keyboard.h>
#include <SDL_keycode.h>
#include <SDL_scancode.h>
#include <string>

[[nodiscard]] static auto to_string_ignoring_mods(const SDL_Keysym &k) -> std::string
{
  if ((k.scancode == SDL_SCANCODE_SPACE) || (k.sym == SDLK_SPACE)) {
    return "<Spc>";
  }

  if ((k.scancode == SDL_SCANCODE_RETURN) || (k.sym == SDLK_RETURN)) {
    return "<Ret>";
  }

  if ((k.scancode == SDL_SCANCODE_RETURN2) || (k.sym == SDLK_RETURN2)) {
    return "<Ret>";
  }

  if ((k.scancode == SDL_SCANCODE_ESCAPE) || (k.sym == SDLK_ESCAPE)) {
    return "<Esc>";
  }

  const auto *out = SDL_GetKeyName(k.sym);
  if (out != nullptr) {
    return out;
  }

  out = SDL_GetScancodeName(k.scancode);
  if (out != nullptr) {
    return out;
  }

  if (k.sym == 0) {
    return "<>";
  }

  return "";
}

//
// Like to_plain_text_string but can print symbols for shift
//
[[nodiscard]] auto to_fmt_text_string(const SDL_Keysym &k) -> std::string
{
  std::string out;

  if (k.mod == KMOD_SHIFT) {
    out = static_cast< unsigned char >(FONT_CHAR_SHIFT);
  } else {
    if ((k.mod & KMOD_LSHIFT) != 0) {
      out = "L-";
      out += static_cast< unsigned char >(FONT_CHAR_SHIFT);
    }
    if ((k.mod & KMOD_RSHIFT) != 0) {
      out = "R-";
      out += static_cast< unsigned char >(FONT_CHAR_SHIFT);
    }
  }

  if (k.mod == KMOD_CTRL) {
    out += "<Ctrl> ";
  } else {
    if ((k.mod & KMOD_LCTRL) != 0) {
      out += "<L-ctrl> ";
    }
    if ((k.mod & KMOD_RCTRL) != 0) {
      out += "<R-ctrl> ";
    }
  }

  if (k.mod == KMOD_ALT) {
    out += "<Alt> ";
  } else {
    if ((k.mod & KMOD_LALT) != 0) {
      out += "<L-alt> ";
    }
    if ((k.mod & KMOD_RALT) != 0) {
      out += "<R-alt> ";
    }
  }

  if (k.mod == KMOD_GUI) {
    out += "<Gui> ";
  } else {
    if ((k.mod & KMOD_LGUI) != 0) {
      out += "<L-gui> ";
    }
    if ((k.mod & KMOD_RGUI) != 0) {
      out += "<R-gui> ";
    }
  }

  if (k.mod == KMOD_NUM) {
    out += "<Numpad> ";
  }
  if (k.mod == KMOD_CAPS) {
    out += "<Caps> ";
  }

  if ((k.scancode == SDL_SCANCODE_LALT) || (k.sym == SDLK_LALT)) {
    out = "<L-Alt>";
  }

  if ((k.scancode == SDL_SCANCODE_LCTRL) || (k.sym == SDLK_LCTRL)) {
    out = "<L-Ctrl>";
  }

  if ((k.scancode == SDL_SCANCODE_LEFT) || (k.sym == SDLK_LEFT)) {
    out = "<Left>";
  }

  if ((k.scancode == SDL_SCANCODE_LGUI) || (k.sym == SDLK_LGUI)) {
    out = "<L-GUI>";
  }

  if ((k.scancode == SDL_SCANCODE_LSHIFT) || (k.sym == SDLK_LSHIFT)) {
    out = "<L-Shift>";
  }

  if ((k.scancode == SDL_SCANCODE_RALT) || (k.sym == SDLK_RALT)) {
    out = "<R-Alt>";
  }

  if ((k.scancode == SDL_SCANCODE_RCTRL) || (k.sym == SDLK_RCTRL)) {
    out = "<R-Ctrl>";
  }

  if ((k.scancode == SDL_SCANCODE_RGUI) || (k.sym == SDLK_RGUI)) {
    out = "<R-GUI>";
  }

  if ((k.scancode == SDL_SCANCODE_RIGHT) || (k.sym == SDLK_RIGHT)) {
    out = "<Right>";
  }

  if ((k.scancode == SDL_SCANCODE_RSHIFT) || (k.sym == SDLK_RSHIFT)) {
    out = "<R-Shift>";
  }

  return out + to_string_ignoring_mods(k);
}

//
// Like to_fmt_text_string but plain text output only
//
[[nodiscard]] auto to_plain_text_string(const SDL_Keysym &k) -> std::string
{
  std::string out;

  if (k.mod == KMOD_SHIFT) {
    out += "<Shift>";
  } else {
    if ((k.mod & KMOD_LSHIFT) != 0) {
      out += "<L-shift> ";
    }
    if ((k.mod & KMOD_RSHIFT) != 0) {
      out += "<R-shift> ";
    }
  }

  if (k.mod == KMOD_CTRL) {
    out += "<Ctrl> ";
  } else {
    if ((k.mod & KMOD_LCTRL) != 0) {
      out += "<L-ctrl> ";
    }
    if ((k.mod & KMOD_RCTRL) != 0) {
      out += "<R-ctrl> ";
    }
  }

  if (k.mod == KMOD_ALT) {
    out += "<Alt> ";
  } else {
    if ((k.mod & KMOD_LALT) != 0) {
      out += "<L-alt> ";
    }
    if ((k.mod & KMOD_RALT) != 0) {
      out += "<R-alt> ";
    }
  }

  if (k.mod == KMOD_GUI) {
    out += "<Gui> ";
  } else {
    if ((k.mod & KMOD_LGUI) != 0) {
      out += "<L-gui> ";
    }
    if ((k.mod & KMOD_RGUI) != 0) {
      out += "<R-gui> ";
    }
  }

  if (k.mod == KMOD_NUM) {
    out += "<Numpad> ";
  }
  if (k.mod == KMOD_CAPS) {
    out += "<Caps> ";
  }

  if ((k.scancode == SDL_SCANCODE_LALT) || (k.sym == SDLK_LALT)) {
    out = "<L-Alt>";
  }

  if ((k.scancode == SDL_SCANCODE_LCTRL) || (k.sym == SDLK_LCTRL)) {
    out = "<L-Ctrl>";
  }

  if ((k.scancode == SDL_SCANCODE_LEFT) || (k.sym == SDLK_LEFT)) {
    out = "<Left>";
  }

  if ((k.scancode == SDL_SCANCODE_LGUI) || (k.sym == SDLK_LGUI)) {
    out = "<L-GUI>";
  }

  if ((k.scancode == SDL_SCANCODE_LSHIFT) || (k.sym == SDLK_LSHIFT)) {
    out = "<L-Shift>";
  }

  if ((k.scancode == SDL_SCANCODE_RALT) || (k.sym == SDLK_RALT)) {
    out = "<R-Alt>";
  }

  if ((k.scancode == SDL_SCANCODE_RCTRL) || (k.sym == SDLK_RCTRL)) {
    out = "<R-Ctrl>";
  }

  if ((k.scancode == SDL_SCANCODE_RGUI) || (k.sym == SDLK_RGUI)) {
    out = "<R-GUI>";
  }

  if ((k.scancode == SDL_SCANCODE_RIGHT) || (k.sym == SDLK_RIGHT)) {
    out = "<Right>";
  }

  if ((k.scancode == SDL_SCANCODE_RSHIFT) || (k.sym == SDLK_RSHIFT)) {
    out = "<R-Shift>";
  }

  return out + to_string_ignoring_mods(k);
}

[[nodiscard]] auto sdlk_normalize(SDL_Keysym k_in) -> SDL_Keysym
{
  SDL_Keysym k = k_in;

  if (((k.mod & KMOD_LSHIFT) != 0) || ((k.mod & KMOD_RSHIFT) != 0)) {
    k.mod &= ~KMOD_SHIFT;
    switch (k.sym) {
      case SDLK_COMMA :
        // <
        k.sym = SDLK_LESS;
        return k;
      case SDLK_MINUS :
        // _
        k.sym = SDLK_UNDERSCORE;
        return k;
      case SDLK_PERIOD :
        // >
        k.sym = SDLK_GREATER;
        return k;
      case SDLK_SLASH :
        // ?
        k.sym = SDLK_QUESTION;
        return k;
      case SDLK_EQUALS :
        // +
        k.sym = SDLK_PLUS;
        return k;
      case SDLK_0 :
        // )
        k.sym = SDLK_RIGHTPAREN;
        return k;
      case SDLK_1 :
        // !
        k.sym = SDLK_EXCLAIM;
        return k;
      case SDLK_2 :
        // @
        k.sym = SDLK_AT;
        return k;
      case SDLK_3 :
        // #
        k.sym = SDLK_HASH;
        return k;
      case SDLK_4 :
        // $
        k.sym = SDLK_DOLLAR;
        return k;
      case SDLK_5 :
        // %
        k.sym = SDLK_PERCENT;
        return k;
      case SDLK_6 :
        // ^
        k.sym = SDLK_CARET;
        return k;
      case SDLK_7 :
        // &
        k.sym = SDLK_AMPERSAND;
        return k;
      case SDLK_8 :
        // *
        k.sym = SDLK_ASTERISK;
        return k;
      case SDLK_9 :
        // (
        k.sym = SDLK_LEFTPAREN;
        return k;
      case SDLK_SEMICOLON :
        // :
        k.sym = SDLK_COLON;
        return k;
      case SDLK_LEFTBRACKET :
        // {
        k.sym = SDLK_LEFTBRACKET;
        return k;
      case SDLK_BACKSLASH :
        // |
        k.sym = SDLK_KP_VERTICALBAR;
        return k;
      case SDLK_RIGHTBRACKET :
        // }
        k.sym = SDLK_RIGHTBRACKET;
        return k;
      case SDLK_HASH :
        // ~
        //
        // Not sure about this one for tilde in US and UK keyboards
        //
        k.sym = SDLK_BACKQUOTE;
        return k;
    }
  }
  return k_in;
}

[[nodiscard]] auto sdlk_eq(const SDL_Keysym &a, const SDL_Keysym &b) -> bool
{
  auto k1 = sdlk_normalize(a);
  auto k2 = sdlk_normalize(b);

  if (compiler_unused) {
    topcon("%s %s %d A [%s] B [%s]\n", __FILE__, __FUNCTION__, __LINE__, to_plain_text_string(a).c_str(), to_plain_text_string(b).c_str());
  }

  //
  // So either shift key works
  //
  if ((k1.mod & KMOD_SHIFT) != 0) {
    k1.mod |= KMOD_SHIFT;
  }
  if ((k2.mod & KMOD_SHIFT) != 0) {
    k2.mod |= KMOD_SHIFT;
  }

  if ((k1.mod & KMOD_CTRL) != 0) {
    k1.mod |= KMOD_CTRL;
  }
  if ((k2.mod & KMOD_CTRL) != 0) {
    k2.mod |= KMOD_CTRL;
  }

  //
  // The chromebook duet reports all keys as num lock on. I'm not sure
  // if I should generally ignore this or now.
  //
  k1.mod &= ~KMOD_NUM;
  k2.mod &= ~KMOD_NUM;

  return (k1.sym == k2.sym) && (k1.mod == k2.mod);
}

[[nodiscard]] auto sdlk_to_scancode(const SDL_Keysym &k) -> SDL_Scancode
{
  if (k.sym == SDLK_0) {
    return SDL_SCANCODE_0;
  }

  if (k.sym == SDLK_1) {
    return SDL_SCANCODE_1;
  }

  if (k.sym == SDLK_2) {
    return SDL_SCANCODE_2;
  }

  if (k.sym == SDLK_3) {
    return SDL_SCANCODE_3;
  }

  if (k.sym == SDLK_4) {
    return SDL_SCANCODE_4;
  }

  if (k.sym == SDLK_5) {
    return SDL_SCANCODE_5;
  }

  if (k.sym == SDLK_6) {
    return SDL_SCANCODE_6;
  }

  if (k.sym == SDLK_7) {
    return SDL_SCANCODE_7;
  }

  if (k.sym == SDLK_8) {
    return SDL_SCANCODE_8;
  }

  if (k.sym == SDLK_9) {
    return SDL_SCANCODE_9;
  }

  if (k.sym == SDLK_a) {
    return SDL_SCANCODE_A;
  }

  if (k.sym == SDLK_AC_BACK) {
    return SDL_SCANCODE_AC_BACK;
  }

  if (k.sym == SDLK_AC_BOOKMARKS) {
    return SDL_SCANCODE_AC_BOOKMARKS;
  }

  if (k.sym == SDLK_AC_FORWARD) {
    return SDL_SCANCODE_AC_FORWARD;
  }

  if (k.sym == SDLK_AC_HOME) {
    return SDL_SCANCODE_AC_HOME;
  }

  if (k.sym == SDLK_AC_REFRESH) {
    return SDL_SCANCODE_AC_REFRESH;
  }

  if (k.sym == SDLK_AC_SEARCH) {
    return SDL_SCANCODE_AC_SEARCH;
  }

  if (k.sym == SDLK_AC_STOP) {
    return SDL_SCANCODE_AC_STOP;
  }

  if (k.sym == SDLK_AGAIN) {
    return SDL_SCANCODE_AGAIN;
  }

  if (k.sym == SDLK_ALTERASE) {
    return SDL_SCANCODE_ALTERASE;
  }

  if (k.sym == SDLK_QUOTE) {
    return SDL_SCANCODE_APOSTROPHE;
  }

  if (k.sym == SDLK_APPLICATION) {
    return SDL_SCANCODE_APPLICATION;
  }

  if (k.sym == SDLK_b) {
    return SDL_SCANCODE_B;
  }

  if (k.sym == SDLK_BACKSLASH) {
    return SDL_SCANCODE_BACKSLASH;
  }

  if (k.sym == SDLK_BACKSPACE) {
    return SDL_SCANCODE_BACKSPACE;
  }

  if (k.sym == SDLK_c) {
    return SDL_SCANCODE_C;
  }

  if (k.sym == SDLK_CANCEL) {
    return SDL_SCANCODE_CANCEL;
  }

  if (k.sym == SDLK_CAPSLOCK) {
    return SDL_SCANCODE_CAPSLOCK;
  }

  if (k.sym == SDLK_CLEAR) {
    return SDL_SCANCODE_CLEAR;
  }

  if (k.sym == SDLK_CLEARAGAIN) {
    return SDL_SCANCODE_CLEARAGAIN;
  }

  if (k.sym == SDLK_COMMA) {
    return SDL_SCANCODE_COMMA;
  }

  if (k.sym == SDLK_COPY) {
    return SDL_SCANCODE_COPY;
  }

  if (k.sym == SDLK_CRSEL) {
    return SDL_SCANCODE_CRSEL;
  }

  if (k.sym == SDLK_CURRENCYSUBUNIT) {
    return SDL_SCANCODE_CURRENCYSUBUNIT;
  }

  if (k.sym == SDLK_CURRENCYUNIT) {
    return SDL_SCANCODE_CURRENCYUNIT;
  }

  if (k.sym == SDLK_CUT) {
    return SDL_SCANCODE_CUT;
  }

  if (k.sym == SDLK_d) {
    return SDL_SCANCODE_D;
  }

  if (k.sym == SDLK_DECIMALSEPARATOR) {
    return SDL_SCANCODE_DECIMALSEPARATOR;
  }

  if (k.sym == SDLK_DELETE) {
    return SDL_SCANCODE_DELETE;
  }

  if (k.sym == SDLK_DOWN) {
    return SDL_SCANCODE_DOWN;
  }

  if (k.sym == SDLK_e) {
    return SDL_SCANCODE_E;
  }

  if (k.sym == SDLK_END) {
    return SDL_SCANCODE_END;
  }

  if (k.sym == SDLK_EQUALS) {
    return SDL_SCANCODE_EQUALS;
  }

  if (k.sym == SDLK_ESCAPE) {
    return SDL_SCANCODE_ESCAPE;
  }

  if (k.sym == SDLK_EXECUTE) {
    return SDL_SCANCODE_EXECUTE;
  }

  if (k.sym == SDLK_EXSEL) {
    return SDL_SCANCODE_EXSEL;
  }

  if (k.sym == SDLK_f) {
    return SDL_SCANCODE_F;
  }

  if (k.sym == SDLK_F1) {
    return SDL_SCANCODE_F1;
  }

  if (k.sym == SDLK_F10) {
    return SDL_SCANCODE_F10;
  }

  if (k.sym == SDLK_F11) {
    return SDL_SCANCODE_F11;
  }

  if (k.sym == SDLK_F12) {
    return SDL_SCANCODE_F12;
  }

  if (k.sym == SDLK_F13) {
    return SDL_SCANCODE_F13;
  }

  if (k.sym == SDLK_F14) {
    return SDL_SCANCODE_F14;
  }

  if (k.sym == SDLK_F15) {
    return SDL_SCANCODE_F15;
  }

  if (k.sym == SDLK_F16) {
    return SDL_SCANCODE_F16;
  }

  if (k.sym == SDLK_F17) {
    return SDL_SCANCODE_F17;
  }

  if (k.sym == SDLK_F18) {
    return SDL_SCANCODE_F18;
  }

  if (k.sym == SDLK_F19) {
    return SDL_SCANCODE_F19;
  }

  if (k.sym == SDLK_F2) {
    return SDL_SCANCODE_F2;
  }

  if (k.sym == SDLK_F20) {
    return SDL_SCANCODE_F20;
  }

  if (k.sym == SDLK_F21) {
    return SDL_SCANCODE_F21;
  }

  if (k.sym == SDLK_F22) {
    return SDL_SCANCODE_F22;
  }

  if (k.sym == SDLK_F23) {
    return SDL_SCANCODE_F23;
  }

  if (k.sym == SDLK_F24) {
    return SDL_SCANCODE_F24;
  }

  if (k.sym == SDLK_F3) {
    return SDL_SCANCODE_F3;
  }

  if (k.sym == SDLK_F4) {
    return SDL_SCANCODE_F4;
  }

  if (k.sym == SDLK_F5) {
    return SDL_SCANCODE_F5;
  }

  if (k.sym == SDLK_F6) {
    return SDL_SCANCODE_F6;
  }

  if (k.sym == SDLK_F7) {
    return SDL_SCANCODE_F7;
  }

  if (k.sym == SDLK_F8) {
    return SDL_SCANCODE_F8;
  }

  if (k.sym == SDLK_F9) {
    return SDL_SCANCODE_F9;
  }

  if (k.sym == SDLK_FIND) {
    return SDL_SCANCODE_FIND;
  }

  if (k.sym == SDLK_g) {
    return SDL_SCANCODE_G;
  }

  if (k.sym == SDLK_BACKQUOTE) {
    return SDL_SCANCODE_GRAVE;
  }

  if (k.sym == SDLK_h) {
    return SDL_SCANCODE_H;
  }

  if (k.sym == SDLK_HELP) {
    return SDL_SCANCODE_HELP;
  }

  if (k.sym == SDLK_HOME) {
    return SDL_SCANCODE_HOME;
  }

  if (k.sym == SDLK_i) {
    return SDL_SCANCODE_I;
  }

  if (k.sym == SDLK_INSERT) {
    return SDL_SCANCODE_INSERT;
  }

  if (k.sym == SDLK_j) {
    return SDL_SCANCODE_J;
  }

  if (k.sym == SDLK_k) {
    return SDL_SCANCODE_K;
  }

  if (k.sym == SDLK_KP_0) {
    return SDL_SCANCODE_KP_0;
  }

  if (k.sym == SDLK_KP_00) {
    return SDL_SCANCODE_KP_00;
  }

  if (k.sym == SDLK_KP_000) {
    return SDL_SCANCODE_KP_000;
  }

  if (k.sym == SDLK_KP_1) {
    return SDL_SCANCODE_KP_1;
  }

  if (k.sym == SDLK_KP_2) {
    return SDL_SCANCODE_KP_2;
  }

  if (k.sym == SDLK_KP_3) {
    return SDL_SCANCODE_KP_3;
  }

  if (k.sym == SDLK_KP_4) {
    return SDL_SCANCODE_KP_4;
  }

  if (k.sym == SDLK_KP_5) {
    return SDL_SCANCODE_KP_5;
  }

  if (k.sym == SDLK_KP_6) {
    return SDL_SCANCODE_KP_6;
  }

  if (k.sym == SDLK_KP_7) {
    return SDL_SCANCODE_KP_7;
  }

  if (k.sym == SDLK_KP_8) {
    return SDL_SCANCODE_KP_8;
  }

  if (k.sym == SDLK_KP_9) {
    return SDL_SCANCODE_KP_9;
  }

  if (k.sym == SDLK_KP_A) {
    return SDL_SCANCODE_KP_A;
  }

  if (k.sym == SDLK_KP_AMPERSAND) {
    return SDL_SCANCODE_KP_AMPERSAND;
  }

  if (k.sym == SDLK_KP_AT) {
    return SDL_SCANCODE_KP_AT;
  }

  if (k.sym == SDLK_KP_B) {
    return SDL_SCANCODE_KP_B;
  }

  if (k.sym == SDLK_KP_BACKSPACE) {
    return SDL_SCANCODE_KP_BACKSPACE;
  }

  if (k.sym == SDLK_KP_BINARY) {
    return SDL_SCANCODE_KP_BINARY;
  }

  if (k.sym == SDLK_KP_C) {
    return SDL_SCANCODE_KP_C;
  }

  if (k.sym == SDLK_KP_CLEAR) {
    return SDL_SCANCODE_KP_CLEAR;
  }

  if (k.sym == SDLK_KP_COLON) {
    return SDL_SCANCODE_KP_COLON;
  }

  if (k.sym == SDLK_KP_COMMA) {
    return SDL_SCANCODE_KP_COMMA;
  }

  if (k.sym == SDLK_KP_D) {
    return SDL_SCANCODE_KP_D;
  }

  if (k.sym == SDLK_KP_DBLAMPERSAND) {
    return SDL_SCANCODE_KP_DBLAMPERSAND;
  }

  if (k.sym == SDLK_KP_DECIMAL) {
    return SDL_SCANCODE_KP_DECIMAL;
  }

  if (k.sym == SDLK_KP_DIVIDE) {
    return SDL_SCANCODE_KP_DIVIDE;
  }

  if (k.sym == SDLK_KP_E) {
    return SDL_SCANCODE_KP_E;
  }

  if (k.sym == SDLK_KP_ENTER) {
    return SDL_SCANCODE_KP_ENTER;
  }

  if (k.sym == SDLK_KP_EQUALS) {
    return SDL_SCANCODE_KP_EQUALS;
  }

  if (k.sym == SDLK_KP_EQUALSAS400) {
    return SDL_SCANCODE_KP_EQUALSAS400;
  }

  if (k.sym == SDLK_KP_EXCLAM) {
    return SDL_SCANCODE_KP_EXCLAM;
  }

  if (k.sym == SDLK_KP_F) {
    return SDL_SCANCODE_KP_F;
  }

  if (k.sym == SDLK_KP_GREATER) {
    return SDL_SCANCODE_KP_GREATER;
  }

  if (k.sym == SDLK_KP_HASH) {
    return SDL_SCANCODE_KP_HASH;
  }

  if (k.sym == SDLK_KP_HEXADECIMAL) {
    return SDL_SCANCODE_KP_HEXADECIMAL;
  }

  if (k.sym == SDLK_KP_LEFTBRACE) {
    return SDL_SCANCODE_KP_LEFTBRACE;
  }

  if (k.sym == SDLK_KP_LEFTPAREN) {
    return SDL_SCANCODE_KP_LEFTPAREN;
  }

  if (k.sym == SDLK_KP_LESS) {
    return SDL_SCANCODE_KP_LESS;
  }

  if (k.sym == SDLK_KP_MEMADD) {
    return SDL_SCANCODE_KP_MEMADD;
  }

  if (k.sym == SDLK_KP_MEMCLEAR) {
    return SDL_SCANCODE_KP_MEMCLEAR;
  }

  if (k.sym == SDLK_KP_MEMDIVIDE) {
    return SDL_SCANCODE_KP_MEMDIVIDE;
  }

  if (k.sym == SDLK_KP_MEMMULTIPLY) {
    return SDL_SCANCODE_KP_MEMMULTIPLY;
  }

  if (k.sym == SDLK_KP_MEMRECALL) {
    return SDL_SCANCODE_KP_MEMRECALL;
  }

  if (k.sym == SDLK_KP_MEMSTORE) {
    return SDL_SCANCODE_KP_MEMSTORE;
  }

  if (k.sym == SDLK_KP_MEMSUBTRACT) {
    return SDL_SCANCODE_KP_MEMSUBTRACT;
  }

  if (k.sym == SDLK_KP_MINUS) {
    return SDL_SCANCODE_KP_MINUS;
  }

  if (k.sym == SDLK_KP_MULTIPLY) {
    return SDL_SCANCODE_KP_MULTIPLY;
  }

  if (k.sym == SDLK_KP_OCTAL) {
    return SDL_SCANCODE_KP_OCTAL;
  }

  if (k.sym == SDLK_KP_PERCENT) {
    return SDL_SCANCODE_KP_PERCENT;
  }

  if (k.sym == SDLK_KP_PERIOD) {
    return SDL_SCANCODE_KP_PERIOD;
  }

  if (k.sym == SDLK_KP_PLUS) {
    return SDL_SCANCODE_KP_PLUS;
  }

  if (k.sym == SDLK_KP_PLUSMINUS) {
    return SDL_SCANCODE_KP_PLUSMINUS;
  }

  if (k.sym == SDLK_KP_POWER) {
    return SDL_SCANCODE_KP_POWER;
  }

  if (k.sym == SDLK_KP_RIGHTBRACE) {
    return SDL_SCANCODE_KP_RIGHTBRACE;
  }

  if (k.sym == SDLK_KP_RIGHTPAREN) {
    return SDL_SCANCODE_KP_RIGHTPAREN;
  }

  if (k.sym == SDLK_KP_SPACE) {
    return SDL_SCANCODE_KP_SPACE;
  }

  if (k.sym == SDLK_KP_TAB) {
    return SDL_SCANCODE_KP_TAB;
  }

  if (k.sym == SDLK_KP_VERTICALBAR) {
    return SDL_SCANCODE_KP_VERTICALBAR;
  }

  if (k.sym == SDLK_KP_XOR) {
    return SDL_SCANCODE_KP_XOR;
  }

  if (k.sym == SDLK_l) {
    return SDL_SCANCODE_L;
  }

  if (k.sym == SDLK_LALT) {
    return SDL_SCANCODE_LALT;
  }

  if (k.sym == SDLK_LCTRL) {
    return SDL_SCANCODE_LCTRL;
  }

  if (k.sym == SDLK_LEFT) {
    return SDL_SCANCODE_LEFT;
  }

  if (k.sym == SDLK_LEFTBRACKET) {
    return SDL_SCANCODE_LEFTBRACKET;
  }

  if (k.sym == SDLK_LGUI) {
    return SDL_SCANCODE_LGUI;
  }

  if (k.sym == SDLK_LSHIFT) {
    return SDL_SCANCODE_LSHIFT;
  }

  if (k.sym == SDLK_m) {
    return SDL_SCANCODE_M;
  }

  if (k.sym == SDLK_MINUS) {
    return SDL_SCANCODE_MINUS;
  }

  if (k.sym == SDLK_MODE) {
    return SDL_SCANCODE_MODE;
  }

  if (k.sym == SDLK_MUTE) {
    return SDL_SCANCODE_MUTE;
  }

  if (k.sym == SDLK_n) {
    return SDL_SCANCODE_N;
  }

  if (k.sym == SDLK_NUMLOCKCLEAR) {
    return SDL_SCANCODE_NUMLOCKCLEAR;
  }

  if (k.sym == SDLK_o) {
    return SDL_SCANCODE_O;
  }

  if (k.sym == SDLK_OPER) {
    return SDL_SCANCODE_OPER;
  }

  if (k.sym == SDLK_OUT) {
    return SDL_SCANCODE_OUT;
  }

  if (k.sym == SDLK_p) {
    return SDL_SCANCODE_P;
  }

  if (k.sym == SDLK_PAGEDOWN) {
    return SDL_SCANCODE_PAGEDOWN;
  }

  if (k.sym == SDLK_PAGEUP) {
    return SDL_SCANCODE_PAGEUP;
  }

  if (k.sym == SDLK_PASTE) {
    return SDL_SCANCODE_PASTE;
  }

  if (k.sym == SDLK_PAUSE) {
    return SDL_SCANCODE_PAUSE;
  }

  if (k.sym == SDLK_PERIOD) {
    return SDL_SCANCODE_PERIOD;
  }

  if (k.sym == SDLK_POWER) {
    return SDL_SCANCODE_POWER;
  }

  if (k.sym == SDLK_PRINTSCREEN) {
    return SDL_SCANCODE_PRINTSCREEN;
  }

  if (k.sym == SDLK_PRIOR) {
    return SDL_SCANCODE_PRIOR;
  }

  if (k.sym == SDLK_q) {
    return SDL_SCANCODE_Q;
  }

  if (k.sym == SDLK_r) {
    return SDL_SCANCODE_R;
  }

  if (k.sym == SDLK_RALT) {
    return SDL_SCANCODE_RALT;
  }

  if (k.sym == SDLK_RCTRL) {
    return SDL_SCANCODE_RCTRL;
  }

  if (k.sym == SDLK_RETURN) {
    return SDL_SCANCODE_RETURN;
  }

  if (k.sym == SDLK_RETURN2) {
    return SDL_SCANCODE_RETURN2;
  }

  if (k.sym == SDLK_RGUI) {
    return SDL_SCANCODE_RGUI;
  }

  if (k.sym == SDLK_RIGHT) {
    return SDL_SCANCODE_RIGHT;
  }

  if (k.sym == SDLK_RIGHTBRACKET) {
    return SDL_SCANCODE_RIGHTBRACKET;
  }

  if (k.sym == SDLK_RSHIFT) {
    return SDL_SCANCODE_RSHIFT;
  }

  if (k.sym == SDLK_s) {
    return SDL_SCANCODE_S;
  }

  if (k.sym == SDLK_SCROLLLOCK) {
    return SDL_SCANCODE_SCROLLLOCK;
  }

  if (k.sym == SDLK_SELECT) {
    return SDL_SCANCODE_SELECT;
  }

  if (k.sym == SDLK_SEMICOLON) {
    return SDL_SCANCODE_SEMICOLON;
  }

  if (k.sym == SDLK_SEPARATOR) {
    return SDL_SCANCODE_SEPARATOR;
  }

  if (k.sym == SDLK_SLASH) {
    return SDL_SCANCODE_SLASH;
  }

  if (k.sym == SDLK_SLEEP) {
    return SDL_SCANCODE_SLEEP;
  }

  if (k.sym == SDLK_SPACE) {
    return SDL_SCANCODE_SPACE;
  }

  if (k.sym == SDLK_STOP) {
    return SDL_SCANCODE_STOP;
  }

  if (k.sym == SDLK_SYSREQ) {
    return SDL_SCANCODE_SYSREQ;
  }

  if (k.sym == SDLK_t) {
    return SDL_SCANCODE_T;
  }

  if (k.sym == SDLK_TAB) {
    return SDL_SCANCODE_TAB;
  }

  if (k.sym == SDLK_THOUSANDSSEPARATOR) {
    return SDL_SCANCODE_THOUSANDSSEPARATOR;
  }

  if (k.sym == SDLK_u) {
    return SDL_SCANCODE_U;
  }

  if (k.sym == SDLK_UNDO) {
    return SDL_SCANCODE_UNDO;
  }

  if (k.sym == SDLK_UP) {
    return SDL_SCANCODE_UP;
  }

  if (k.sym == SDLK_v) {
    return SDL_SCANCODE_V;
  }

  if (k.sym == SDLK_VOLUMEDOWN) {
    return SDL_SCANCODE_VOLUMEDOWN;
  }

  if (k.sym == SDLK_VOLUMEUP) {
    return SDL_SCANCODE_VOLUMEUP;
  }

  if (k.sym == SDLK_w) {
    return SDL_SCANCODE_W;
  }

  if (k.sym == SDLK_x) {
    return SDL_SCANCODE_X;
  }

  if (k.sym == SDLK_y) {
    return SDL_SCANCODE_Y;
  }

  if (k.sym == SDLK_z) {
    return SDL_SCANCODE_Z;
  }

  return SDL_SCANCODE_UNKNOWN;
}
