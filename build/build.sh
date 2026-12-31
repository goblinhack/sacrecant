#!/bin/bash
#
# Copyright (C) goblinhack@gmail.com
#
# This game is free software; you can redistribute it and/or
# modify it under the terms of the GNU Library General Public
# License as published by the Free Software Foundation; either
# version 2 of the License, or (at your option) any later version.
#
# This game is distributed in the hope that it will be fun,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# Library General Public License for more details.
#
# You should have received a copy of the GNU Library General Public
# License along with this game; if not, write to the Free
# Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
#

. ./build/common.sh

TARGET=sacrecant

#
# The default MINGW32 and MINGW64 environments build binaries using the older
#  MSVCRT library that should be present on all Windows systems.
#
# The MINGW UCRT environments build binaries using the newer UCRT library that
# is only known to be present on Windows 10. It should produce binaries more
# compatible with MSVC-compiled binaries, but not with the MSVCRT environment.
#
MSYS_PATH=mingw64   
MINGW_PKG_TYPE=mingw-w64

MSYS_PATH=clang64
MINGW_PKG_TYPE=mingw-w64-clang

MSYS_PATH=ucrt64  
MINGW_PKG_TYPE=mingw-w64-ucrt

# An MSYS2 shell says which environment it is, e.g. /clangarm64 for Windows on ARM
if [[ ${MINGW_PREFIX:-} == /* ]]; then
  MSYS_PATH=${MINGW_PREFIX#/}
fi

# Prefer gnu over freebsd coreutils
PATH=/opt/local/libexec/gnubin:$PATH
export PATH

function help_full()
{
    case $(uname) in
    Linux)
      if [ "$DISTRO" = "fedora" ]; then
        log_warn "You may need to install:"
        log_warn "  dnf install -y automake"
        log_warn "  dnf install -y findutils"
        log_warn "  dnf install -y gcc-c++"
        log_warn "  dnf install -y git"
        log_warn "  dnf install -y libfishsound-devel"
        log_warn "  dnf install -y libmikmod-devel"
        log_warn "  dnf install -y make"
        log_warn "  dnf install -y SDL2 SDL2-devel"
        log_warn "  dnf install -y SDL2_mixer-devel"
        log_warn "  dnf install -y SDL2_mixer"
        log_warn "  dnf install -y vim"
        echo "Enter 'y' to run the above?"
        read answer
        if [[ "$answer" = "y" ]]; then
          dnf install -y \
                automake \
                findutils \
                gcc-c++ \
                git \
                libfishsound-devel \
                libmikmod-devel \
                make \
                SDL2 SDL2-devel \
                SDL2_mixer \
                SDL2_mixer-devel \
                vim
        fi
      fi

      if [ "$DISTRO" = "ubuntu" ]; then
        log_warn "You may need to install:"
        log_warn "  sudo apt-get install -y"
        log_warn "  sudo apt-get install -y build-essential"
        log_warn "  sudo apt-get install -y clang"
        log_warn "  sudo apt-get install -y clang-format"
        log_warn "  sudo apt-get install -y g++"
        log_warn "  sudo apt-get install -y git"
        log_warn "  sudo apt-get install -y libegl1"
        log_warn "  sudo apt-get install -y libfishsound1-dev"
        log_warn "  sudo apt-get install -y libflac-dev"
        log_warn "  sudo apt-get install -y libfluidsynth-dev"
        log_warn "  sudo apt-get install -y libfreetype6-dev"
        log_warn "  sudo apt-get install -y libgl1"
        log_warn "  sudo apt-get install -y libglvnd0"
        log_warn "  sudo apt-get install -y libglx0"
        log_warn "  sudo apt-get install -y libgles-dev"
        log_warn "  sudo apt-get install -y libmikmod-dev"
        log_warn "  sudo apt-get install -y liboggz2-dev"
        log_warn "  sudo apt-get install -y libsdl2-2.0-0"
        log_warn "  sudo apt-get install -y libsdl2-dev"
        log_warn "  sudo apt-get install -y libsdl2-mixer-2.0-0"
        log_warn "  sudo apt-get install -y libsdl2-mixer-dev"
        log_warn "  sudo apt-get install -y libsmpeg-dev"
        log_warn "  sudo apt-get install -y libx11-6"
        log_warn "  sudo apt-get install -y libxext6"
        log_warn "  sudo apt-get install -y liblz4-dev"
        log_warn "  sudo apt-get install -y ssh"
        log_warn "  sudo apt-get install -y vim"
        log_warn "  sudo apt-get install -y xutils-dev"

        echo "Enter 'y' to run the above?"
        read answer
        if [[ "$answer" = "y" ]]; then
          sudo apt-get install -y \
                     build-essential \
                     clang \
                     clang-format \
                     g++ \
                     git \
                     libegl1 \
                     libfishsound1-dev \
                     libflac-dev \
                     libfluidsynth-dev \
                     libfreetype6-dev \
                     libgl1 \
                     libglvnd0 \
                     libglx0 \
                     libgles-dev \
                     libmikmod-dev \
                     liboggz2-dev \
                     libsdl2-2.0-0 \
                     libsdl2-dev \
                     libsdl2-mixer-2.0-0 \
                     libsdl2-mixer-dev \
                     libsmpeg-dev \
                     libx11-6 \
                     libxext6 \
                     liblz4-dev \
                     ssh \
                     vim \
                     xutils-dev
        fi
      fi
      ;;
    *MING*|*MSYS*)
      log_warn "You may need to install:"
      log_warn "  pacman -S git make vim base-devel --needed"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-ag"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-binutils"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-bzip2"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-clang"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-clang-tools-extra"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-crt-git"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-expat"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-flac"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-fluidsynth"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-gcc"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-gcc-libs"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-gdb"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-gdbm"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-gettext"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-giflib"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-glib2"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-gmp"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-headers-git"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-isl"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libffi"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libiconv"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libjpeg-turbo"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libmad"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libmodplug"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libogg"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libpng"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libsndfile"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libsystre"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libtiff"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libtre-git"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libunwind"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libvorbis"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libwebp"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-libwinpthread-git"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-lld"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-llvm"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-lz4"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-mpc"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-mpfr"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-openssl"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-portaudio"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-python"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-readline"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-SDL"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-SDL2"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-SDL2_mixer"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-smpeg2"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-speex"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-speexdsp"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-termcap"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-windows-default-manifest"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-winpthreads-git"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-xz"
      log_warn "  pacman -Sy ${MINGW_PKG_TYPE}-x86_64-zlib"

      echo "Enter 'y' to run the above?"
      read answer
      if [[ "$answer" = "y" ]]; then
        pacman -S git make vim base-devel --needed \
                           ${MINGW_PKG_TYPE}-x86_64-ag \
                           ${MINGW_PKG_TYPE}-x86_64-binutils \
                           ${MINGW_PKG_TYPE}-x86_64-bzip2 \
                           ${MINGW_PKG_TYPE}-x86_64-clang \
                           ${MINGW_PKG_TYPE}-x86_64-clang-tools-extra \
                           ${MINGW_PKG_TYPE}-x86_64-crt-git \
                           ${MINGW_PKG_TYPE}-x86_64-expat \
                           ${MINGW_PKG_TYPE}-x86_64-flac \
                           ${MINGW_PKG_TYPE}-x86_64-fluidsynth \
                           ${MINGW_PKG_TYPE}-x86_64-gcc \
                           ${MINGW_PKG_TYPE}-x86_64-gcc-libs \
                           ${MINGW_PKG_TYPE}-x86_64-gdb \
                           ${MINGW_PKG_TYPE}-x86_64-gdbm \
                           ${MINGW_PKG_TYPE}-x86_64-gettext \
                           ${MINGW_PKG_TYPE}-x86_64-giflib \
                           ${MINGW_PKG_TYPE}-x86_64-glib2 \
                           ${MINGW_PKG_TYPE}-x86_64-gmp \
                           ${MINGW_PKG_TYPE}-x86_64-headers-git \
                           ${MINGW_PKG_TYPE}-x86_64-isl \
                           ${MINGW_PKG_TYPE}-x86_64-libffi \
                           ${MINGW_PKG_TYPE}-x86_64-libiconv \
                           ${MINGW_PKG_TYPE}-x86_64-libjpeg-turbo \
                           ${MINGW_PKG_TYPE}-x86_64-libmad \
                           ${MINGW_PKG_TYPE}-x86_64-libmodplug \
                           ${MINGW_PKG_TYPE}-x86_64-libogg \
                           ${MINGW_PKG_TYPE}-x86_64-libpng \
                           ${MINGW_PKG_TYPE}-x86_64-libsndfile \
                           ${MINGW_PKG_TYPE}-x86_64-libsystre \
                           ${MINGW_PKG_TYPE}-x86_64-libtiff \
                           ${MINGW_PKG_TYPE}-x86_64-libtre-git \
                           ${MINGW_PKG_TYPE}-x86_64-libunwind \
                           ${MINGW_PKG_TYPE}-x86_64-libvorbis \
                           ${MINGW_PKG_TYPE}-x86_64-libwebp \
                           ${MINGW_PKG_TYPE}-x86_64-libwinpthread-git \
                           ${MINGW_PKG_TYPE}-x86_64-lld \
                           ${MINGW_PKG_TYPE}-x86_64-llvm \
                           ${MINGW_PKG_TYPE}-x86_64-lz4 \
                           ${MINGW_PKG_TYPE}-x86_64-mpc \
                           ${MINGW_PKG_TYPE}-x86_64-mpfr \
                           ${MINGW_PKG_TYPE}-x86_64-openssl \
                           ${MINGW_PKG_TYPE}-x86_64-portaudio \
                           ${MINGW_PKG_TYPE}-x86_64-python \
                           ${MINGW_PKG_TYPE}-x86_64-readline \
                           ${MINGW_PKG_TYPE}-x86_64-SDL \
                           ${MINGW_PKG_TYPE}-x86_64-SDL2 \
                           ${MINGW_PKG_TYPE}-x86_64-SDL2_mixer \
                           ${MINGW_PKG_TYPE}-x86_64-smpeg2 \
                           ${MINGW_PKG_TYPE}-x86_64-speex \
                           ${MINGW_PKG_TYPE}-x86_64-speexdsp \
                           ${MINGW_PKG_TYPE}-x86_64-termcap \
                           ${MINGW_PKG_TYPE}-x86_64-windows-default-manifest \
                           ${MINGW_PKG_TYPE}-x86_64-winpthreads-git \
                           ${MINGW_PKG_TYPE}-x86_64-xz \
                           ${MINGW_PKG_TYPE}-x86_64-zlib
      fi
      ;;
    *Darwin*)
      log_warn "For MAC ports install:"
      log_warn "  sudo port install libsdl2 libsdl2_mixer"
      log_warn "  sudo port install SDL3 SDL3_mixer"
      log_warn "For homebrew install:"
      log_warn "  brew install make llvm automake sdl2 sdl2_mixer"
      ;;
    esac
}

function sdl_help()
{
    log_err "I need SDL2 and SDL2 mixer installed"
    help_full
    exit 1
}

function gcc_help()
{
    log_err "No g++ or clang compiler found"
    help_full
    exit 1
}

###############################################################################
# How many cores?
###############################################################################
function get_core_count()
{
  case "$MY_OS_NAME" in
      *Darwin*)
        # system_profiler gives the same answer, but is much slower
        CORES=$(sysctl -n hw.physicalcpu 2>/dev/null)
      ;;
      *inux*|*MING*|*MSYS*)
        # counting lines of /proc/cpuinfo matched two per cpu
        CORES=$(nproc 2>/dev/null)
      ;;
  esac

  if [ "$CORES" != "" ]
  then
      log_info "Multicore                  : ($CORES cpus)"

      CORES="-j $CORES"
  fi
}

# https://superuser.com/questions/1156036/how-to-tell-whether-it-is-fedora-or-debian-using-a-shell-script
known_compatible_distros=(
                        "wifislax"
                        "kali"
                        "parrot"
                        "backbox"
                        "blackarch"
                        "cyborg"
                        "ubuntu"
                        "debian"
                        "suse"
                        "centos"
                        "gentoo"
                        "fedora"
                        "red hat"
                        "redhat"
                        "arch"
                        "openmandriva"
                        "darwin"
                    )

###############################################################################
# Determine OS platform
# https://askubuntu.com/questions/459402/how-to-know-if-the-running-platform-is-ubuntu-or-centos-with-help-of-a-bash-scri
###############################################################################
function detect_distro_phase0() 
{
  UNAME=$(uname | tr "[:upper:]" "[:lower:]")
  # If Linux, try to determine specific distribution
  if [ "$UNAME" == "linux" ]; then
      # If available, use LSB to identify distribution
      if [ -f /etc/lsb-release -o -d /etc/lsb-release.d ]; then
          export DISTRO=$(lsb_release -i | cut -d: -f2 | sed s/'^\t'//)
      # Otherwise, use release info file
      else
          export DISTRO=$(ls -d /etc/[A-Za-z]*[_-][rv]e[lr]* | grep -v "lsb" | cut -d'/' -f3 | cut -d'-' -f1 | cut -d'_' -f1)
      fi
  fi

  # For everything else (or if above failed), just use generic identifier
  [ "$DISTRO" == "" ] && export DISTRO=$UNAME
  unset UNAME
}

###############################################################################
# First phase of Linux distro detection based on uname output
###############################################################################
function detect_distro_phase1() 
{
    for i in "${known_compatible_distros[@]}"; do
        uname -a | grep "${i}" -i > /dev/null
        if [ "$?" = "0" ]; then
            DISTRO="${i}"
            break
        fi
    done
}

###############################################################################
# Second phase of Linux distro detection based on architecture and version file
###############################################################################
function detect_distro_phase2() 
{
    osversionfile_dir=/etc/

    if [ "${DISTRO}" = "Unknown Linux" ]; then
        if [ -f ${osversionfile_dir}"fedora-release" ]; then
            DISTRO="fedora"
        elif [ -f ${osversionfile_dir}"centos-release" ]; then
            DISTRO="centos"
        elif [ -f ${osversionfile_dir}"gentoo-release" ]; then
            DISTRO="gentoo"
        elif [ -f ${osversionfile_dir}"redhat-release" ]; then
            DISTRO="redhat"
        elif [ -f ${osversionfile_dir}"SuSE-release" ]; then
            DISTRO="suse"
        elif [ -f ${osversionfile_dir}"debian_version" ]; then
            DISTRO="debian"
        fi
    fi
}

###############################################################################
# Detect distro
###############################################################################
function detect_distro() 
{
  detect_distro_phase0
  detect_distro_phase1
  detect_distro_phase2
  log_info "Distro/os                  : $DISTRO"
}

###############################################################################
# Detect SDL
###############################################################################
function detect_sdl() 
{
  case "$MY_OS_NAME" in
      *MING*|*MSYS*)
          for i in \
              $(which sdl2-config) \
              /${MSYS_PATH}/bin/sdl2-config
          do
              if [ -x "$i" ]; then
                  SDL2_CONFIG=$i
                  break
              fi
          done
      ;;
      *)
          for i in \
              $(which sdl2-config) \
              /opt/local/bin/sdl2-config \
              /usr/bin/sdl2-config
          do
              if [ -x "$i" ]; then
                  SDL2_CONFIG=$i
                  break
              fi
          done
      ;;
  esac

  if [[ $OPT_SDL3 != "" ]]; then
      #
      # Build against SDL3 and SDL3_mixer instead of SDL2. This defines USE_SDL3 for the sources.
      #
      if [[ $OPT_WEB_BUILD != "" ]]; then
          log_err "The web build does not support SDL3 yet; drop --sdl3 or --web"
          exit 1
      fi

      if ! pkg-config --exists sdl3 sdl3-mixer 2>/dev/null; then
          log_err "I need SDL3 and SDL3 mixer installed (pkg-config must find sdl3 and sdl3-mixer)"
          help_full
          exit 1
      fi

      SDL2_INC_PATH=$(pkg-config --variable=includedir sdl3)

      log_info "SDL3 version               : "$(pkg-config --modversion sdl3)
      log_info "SDL3 mixer version         : "$(pkg-config --modversion sdl3-mixer)
      log_info "SDL3 CFLAGS                : "$(pkg-config --cflags sdl3 sdl3-mixer)
      log_info "SDL3 libs                  : "$(pkg-config --libs sdl3 sdl3-mixer)

      CFLAGS+=" "$(pkg-config --cflags sdl3 sdl3-mixer | sed 's/ \-D_REENTRANT//g')
      CFLAGS+=" -DUSE_SDL3"
      LDLIBS=$(pkg-config --libs sdl3 sdl3-mixer)
  else
      SDL2_SCORE=0

      if [ "$SDL2_CONFIG" != "" ]; then
          #
          # Handle -I/x/y/z xxxxx
          #
          SDL2_INC_PATH=$($SDL2_CONFIG --cflags | sed -e 's/.*-I\([a-zA-Z\/@_0-9:\.]*\) .*/\1/g' -e 's/\-.*//g')

          #
          # Try again, but assume there is only one arg e.g. -I/x/y/z
          #
          if [[ "$SDL2_INC_PATH" = "" ]]; then
              SDL2_INC_PATH=$($SDL2_CONFIG --cflags | sed -e 's/.*-I\([a-zA-Z\/@_0-9:\.]*\) */\1/g' -e 's/\-.*//g')
          fi

          if [[ "$SDL2_INC_PATH" != "" ]]; then
              find "$SDL2_INC_PATH" | grep -q SDL_mixer.h
              if [ $? -eq 0 ]; then
                  SDL2_SCORE=$((SDL2_SCORE + 1))
                  SDL2_MIXER=$(find "$SDL2_INC_PATH" -name SDL_mixer.h)
              fi
          fi
      fi

      log_info "SDL2 config                : $SDL2_CONFIG"
      log_info "SDL2 version               : "$($SDL2_CONFIG --version 2>/dev/null)
      log_info "SDL2 libs                  : "$($SDL2_CONFIG --libs 2>/dev/null)
      log_info "SDL2 static libs           : "$($SDL2_CONFIG --static-libs 2>/dev/null)
      log_info "SDL2 CFLAGS                : "$($SDL2_CONFIG --cflags 2>/dev/null)
      log_info "SDL2 prefix                : "$($SDL2_CONFIG --prefix 2>/dev/null)
      log_info "SDL2 exec-prefix           : "$($SDL2_CONFIG --exec-prefix 2>/dev/null)
      log_info "SDL2 include path          : $SDL2_INC_PATH"
      log_info "SDL2 mixer.h               : $SDL2_MIXER"
      #log_info "SDL2 found                 : $SDL2_SCORE"

      if [[ $SDL2_SCORE != "1" ]]; then
          sdl_help
          exit 1
      fi

      if [[ $OPT_WEB_BUILD = "" ]]; then
          #
          # Gives warnings at runtime on MACOS
          #
          SDL_LIBS=$($SDL2_CONFIG --libs)
          if [ $? -ne 0 ]
          then
              sdl_help
              exit 1
          fi
          
          CFLAGS+=$($SDL2_CONFIG --cflags | sed 's/ \-D_REENTRANT//g')
          if [ $? -ne 0 ]
          then
              sdl_help
              exit 1
          fi

          #
          # -funwind-tables and -rdynamic for backtrace info on linux.
          # But it seemed to help little.
          #
          LDLIBS="$SDL_LIBS"
          LDLIBS+=" -lSDL2_mixer"
      fi
  fi

}

###############################################################################
# Only touch a generated file if its contents changed, so make does not rebuild
###############################################################################
function replace_if_changed()
{
    if [[ -f $2 && "$(cat $1)" == "$(cat $2)" ]]; then
        rm -f $1
    else
        mv -f $1 $2
    fi
}

###############################################################################
# Common config file
###############################################################################
function build_config_file() 
{
    CONFIG_H=src/cfg.hpp
    CFLAGS+=" -include cfg.hpp"

    echo "#include \"my_cfg.hpp\"" > $CONFIG_H.tmp
    echo "#define MYVER \"$MYVER\"" >> $CONFIG_H.tmp
    replace_if_changed $CONFIG_H.tmp $CONFIG_H
}

###############################################################################
# Build LZ4 info
###############################################################################
function build_lz4_info() 
{
  if [[ -f /usr/include/lz4.h ]]; then
      OPT_LZ4=1
  elif [[ -f /opt/local/include/lz4.h ]]; then
      CFLAGS+=" -I/opt/local/include"
      OPT_LZ4=1
  elif [[ -f /${MSYS_PATH}/include/lz4.h ]]; then
      CFLAGS+=" -I/${MSYS_PATH}/include"
      OPT_LZ4=1
  elif [[ -f $SDL2_INC_PATH/../lz4.h ]]; then
      #
      # last resort
      #
      CFLAGS+=" -I$SDL2_INC_PATH/.."
      OPT_LZ4=1
  fi

  if [[ $OPT_LZ4 != "" ]]; then
      #
      # LZ0 to LZ4 comparisons:
      #
      # LZ0 compressed 1239Mb (1299692095 bytes) -> 17Mb (18108144 bytes) took 122 ms
      # LZ0 decompress 17Mb (18108144 bytes) -> 1239Mb (1299692095 bytes) took 1311 ms (appdata/sacrecant/saved-slot-0)
      #
      # LZ4 compressed 1239Mb (1299692095 bytes) -> 15Mb (15982242 bytes) took 121 ms
      # LZ4 decompress 15Mb (15982242 bytes) -> 1239Mb (1299692095 bytes) took 63 ms (appdata/sacrecant/saved-slot-0)
      #
      CFLAGS+=" -DUSE_LZ4"
      LDLIBS+=" -llz4"

      log_info "Have LZ4                   : Yes"
  else
      log_info "Have LZ4                   : No"
  fi
}

###############################################################################
# Common config file
###############################################################################
function build_compiler_flags() 
{
  EXTRA_CHECKS=" -fsanitize=address -fsanitize=undefined -fno-omit-frame-pointer -fno-common"

  if [[ $OPT_WEB_BUILD = "" ]]; then
    case "$MY_OS_NAME" in
      *MSYS*)
          log_err "Please compile for ming64, not msys"
          exit 1
          ;;
      *MING*|*MSYS*)
          PATH=/${MSYS_PATH}/bin:$PATH
          EXE=".exe"
          CFLAGS+=" -I/${MSYS_PATH}/ginclude "
          LDLIBS+=" -L/${MSYS_PATH}/glib/"
          LDLIBS=$(echo $LDLIBS | sed -e 's/-lmingw32 //g')
          LDLIBS+=" -funwind-tables"
          LDLIBS+=" -lstdc++"
          # The clang environments (e.g. CLANGARM64) use LLVM's libc++ and have no GNU libraries
          if [[ $MSYS_PATH != clang* ]]; then
            LDLIBS+=" -lstdc++exp"
          fi

          if [[ $OPT_GLES_BUILD = "" ]]; then
            LDLIBS+=" -lopengl32"
          else
            LDLIBS+=" -lGLESv2"
          fi

          LDLIBS+=" -lpthread"
          LDLIBS+=" /${MSYS_PATH}/lib/libSDL2_mixer.a"
          LDLIBS+=" -lintl -ldbghelp"
          if [[ $MSYS_PATH != clang* ]]; then
            LDLIBS+=" -L/${MSYS_PATH}/lib/binutils -lbfd -liberty"
          fi

          if [ -f /${MSYS_PATH}/lib/libunwind.a ]; then
            LDLIBS+=" -lunwind"
            log_info "Have libunwind             : Yes"
          else
            log_info "Have libunwind             : No"
          fi

          #
          # Clang supports PDB debug file creation, but you need to do the following to enable it.
          #
          # -fno-emulated-tls is needed to work around a thread_local issue with lld
          #
          CFLAGS+=" -g"
          if [[ $OPT_GCC = "" ]]; then
            #
            # GCC says cannot be used with precompiled headers
            #
            CFLAGS+=" -gcodeview"
            #
            # GCC does not like
            #
            CFLAGS+=" -fno-emulated-tls"
          fi

          #
          # The space after pdb= is intentional to use the executable name for PDB file generation.
          #
          LDFLAGS+=" -g -Wl,--pdb= "
          if [[ $OPT_GCC = "" ]]; then
            #
            # GCC does not like
            #
            LDFLAGS+=" -fno-emulated-tls"
            #
            # Clang linker
            #
            LDFLAGS+=" -fuse-ld=lld "
          fi

          ;;
      *Darwin*)
          EXE=""
          LDLIBS+=" -funwind-tables"

          if [[ $OPT_GLES_BUILD = "" ]]; then
            LDLIBS+=" -Wl,-framework,Opengl"
          else
            LDLIBS+=" -lGLESv2"
          fi

          if [[ $OPT_SANITY_BUILD != "" ]]; then
              CFLAGS+="$EXTRA_CHECKS"
              LDFLAGS+="$EXTRA_CHECKS"
          fi
          LDFLAGS+=" -rdynamic"

          if [[ -f /opt/local/libexec/llvm-devel/lib/libunwind/libunwind.a ]]; then
            #
            # Can't seem to link it and get it to work!
            #
            # LDLIBS+=" -L/opt/local/libexec/llvm-devel/lib/libunwind -lunwind"
            log_info "Have libunwind             : Yes"
          else
            log_info "Have libunwind             : No"
          fi
          ;;
      *inux*)
          EXE=""
          if [[ $OPT_GLES_BUILD = "" ]]; then
            LDLIBS+=" -lGL"
          else
            LDLIBS+=" -lGLESv2"
          fi

          if [[ $OPT_SANITY_BUILD != "" ]]; then
              CFLAGS+="$EXTRA_CHECKS"
              LDFLAGS+="$EXTRA_CHECKS"
          fi
          LDFLAGS+=" -rdynamic"

          pkg-config --print-provides libunwind >/dev/null 2>/dev/null
          if [[ $? -eq 0 ]]; then
            LDLIBS+=" -lunwind"
            log_info "Have libunwind             : Yes"
          else
            log_info "Have libunwind             : No"
          fi
          ;;
      *)
          EXE=""
          ;;
    esac
  fi

  if [[ $OPT_WEB_BUILD != "" ]]; then
    EXE=".html"
  fi

  #
  # Better to leave off for production
  #
  # Windows builds also fail due to missing headers
  #
  WERROR=""
  if [[ $OPT_DEBUG_BUILD != "" ]]; then
      WERROR="-Werror"
  fi

  cd src || exit

  if [[ $OPT_PROFILE_BUILD != "" ]]; then
      CFLAGS+=" -pg"
      LDFLAGS+=" -pg"
  fi

  if [[ $OPT_SANITY_BUILD != "" ]]; then
      CFLAGS+=" -DSANITY_BUILD"
  fi

  if [[ $OPT_DEBUG_BUILD != "" || $OPT_SANITY_BUILD != "" ]]; then
      CFLAGS+=" -DDEBUG_BUILD"
  else
      CFLAGS+=" -DRELEASE_BUILD"
  fi

  if [[ $OPT_WEB_BUILD != "" ]]; then
      CFLAGS+=" -DWEB_BUILD"
  fi

  if [[ $OPT_WEB_THREADS_BUILD != "" ]]; then
      CFLAGS+=" -DWEB_THREADS_BUILD"
  fi

  if [[ $OPT_GLES_BUILD != "" ]]; then
      CFLAGS+=" -DGLES_BUILD"
  fi

  if [[ $OPT_GITHUB_BUILD != "" ]]; then
      CFLAGS+=" -DGITHUB_BUILD"
  fi

  build_lz4_info

  #
  # LLD is faster
  #
  # Needed to create PDB files
  #
  LLVM_PATH=$(clang++ -v 2>&1 | grep InstalledDir | sed 's/^.* //g' | sed 's/\(^.*\)\/.*/\1/g')
  LLVM_PATH=/Applications/Xcode.app/Contents/Developer/

  if [[ $(which xxxx_mold 2>/dev/null) ]]; then # binary seems to hang when using mold
    LDFLAGS+=" -fuse-ld=mold"
    log_info "Have mold                  : Yes"
  elif [[ $(which xxxx_ld64.lld-mp-21 2>/dev/null) ]]; then
    # Need in path first /opt/local/bin/
    LDFLAGS+=" -fuse-ld=lld"
    log_info "Have lld                   : Yes"
  elif [ -x $LLVM_PATH/bin/lld ]; then
    LDFLAGS+=" -fuse-ld=lld"
    log_info "Have lld                   : Yes"
  else
    log_info "Have mold                  : No"
    log_info "Have lld                   : No"
  fi

  log_info "Have llvm                  : $LLVM_PATH/bin"

  if [[ $OPT_ASAN != "" ]]; then
    CFLAGS+=" -fsanitize=address,undefined -fno-omit-frame-pointer"
    LDFLAGS+=" -fsanitize=address,undefined"
  fi

  #
  # Opt in with LTO=1 to try link time optimization on release builds
  #
  if [[ $OPT_LTO_BUILD != "" ]]; then
    CFLAGS+=" -flto"
    LDFLAGS+=" -flto"
  elif [[ ${LTO:-} == "1" && ${OPT_RELEASE_BUILD:-} != "" ]]; then
    CFLAGS+=" -flto"
    LDFLAGS+=" -flto"
  fi

  if [[ $OPT_WEB_BUILD != "" ]]; then
    CFLAGS+=" -fwasm-exceptions -s USE_SDL=2 -s USE_SDL_MIXER=2 -s USE_SDL_IMAGE=2 -s SDL2_IMAGE_FORMATS='[\"tga\"]'"

    LDFLAGS+=" -fwasm-exceptions \
      --profiling-funcs \
      -s ALLOW_MEMORY_GROWTH \
      -s ASSERTIONS=2 \
      -s GL_FFP_ONLY \
      -s GL_UNSAFE_OPTS \
      -s LEGACY_GL_EMULATION=1 \
      -s SDL2_IMAGE_FORMATS='[\"tga\"]' \
      -s STACK_SIZE=655360 \
      -s USE_SDL_IMAGE=2 \
      -s USE_SDL_MIXER=2 \
      -s USE_SDL=2 \
      -s USE_WEBGL2=1 \
      -s WASM=1 \
      "

    if [[ ${OPT_WEB_THREADS_BUILD:-} != "" ]]; then
      CFLAGS+=" -pthread"
      LDFLAGS+=" -s TOTAL_MEMORY=256MB"
    fi
  fi

  #
  # Hard code on for me
  #
  $(grep -q goblinhack ~/.gitconfig 2>/dev/null)
  GOBLINHACK=$?
  if [[ $GOBLINHACK -eq 0 ]]; then # 0 means ~/.gitconfig mentions goblinhack; any value, even 1, is a non-empty string
    WERROR="-Werror"
  fi

  MAKEFILE=../build/Makefile.template

  if [[ $OPT_RELEASE_BUILD != "" ]]; then
      COMPILER_DEBUG="-g0"
      COMPILER_FLAGS="$WERROR $CFLAGS -O3 $COMPILER_DEBUG"
  elif [[ $OPT_FAST_BUILD != "" ]]; then
      COMPILER_DEBUG="-fno-standalone-debug -gline-tables-only"
      COMPILER_FLAGS="$WERROR $CFLAGS -O0 $COMPILER_DEBUG"
  else
      COMPILER_DEBUG="-g3"
      COMPILER_FLAGS="$WERROR $CFLAGS $COMPILER_DEBUG"
  fi
  echo "COMPILER_FLAGS=$COMPILER_FLAGS" > $MAKEFILE

  if [[ $OPT_SANITY_BUILD != "" ]]; then
      GCC_STACK_CHECK="-fstack-protector-all -D_FORTIFY_SOURCE=2"
      GCC_STACK_CHECK="-fstack-protector-all"
  else
      GCC_STACK_CHECK=
  fi

  CHOSEN_COMPILER=

  case "$MY_OS_NAME" in
      *MING*|*MSYS*)
          echo "MINGW=1" >> $MAKEFILE

          #
          # Defaults
          #
          if [[ $CHOSEN_COMPILER = "" ]]; then
            CC=/${MSYS_PATH}/bin/g++.exe
            if [[ -x $CC ]]; then
              echo "CC=/${MSYS_PATH}/bin/g++.exe" >> $MAKEFILE
              CHOSEN_COMPILER="gcc"
            fi
          fi

          if [[ $CHOSEN_COMPILER = "" ]]; then
            CC=/${MSYS_PATH}/bin/clang++.exe
            if [[ -x $CC ]]; then
              echo "CC=/${MSYS_PATH}/bin/clang++.exe" >> $MAKEFILE
              CHOSEN_COMPILER="clang"
            fi
          fi

          #
          # Choice
          #
          if [[ $OPT_GCC = "" ]]; then
            CC=/${MSYS_PATH}/bin/clang++.exe
            if [[ -x $CC ]]; then
              echo "CC=/${MSYS_PATH}/bin/clang++.exe" >> $MAKEFILE
              CHOSEN_COMPILER="clang"
            fi
          fi

          #
          # To resolve WinMain, add these at the end again
          #
          LDLIBS+=" -lmingw32 -mwindows /${MSYS_PATH}/lib/libSDL2main.a -L/${MSYS_PATH}/lib -lSDL2main -lSDL2"
      ;;
      *)
          #
          # Defaults
          #
          g++ --version > /dev/null 2>/dev/null
          if [ $? -eq 0 ]
          then
              echo "CC=g++" >> $MAKEFILE
              CC=g++
              CHOSEN_COMPILER="gcc"
          fi

          if [[ $CHOSEN_COMPILER = "" ]]; then
              clang++ --version > /dev/null 2>/dev/null
              if [ $? -eq 0 ]; then
                  echo "CC=clang++" >> $MAKEFILE
                  CC=clang++
                  CHOSEN_COMPILER="clang"
              fi
          fi

          #
          # Choice
          #
          if [[ $OPT_GCC = "" ]]; then
              clang++ --version > /dev/null 2>/dev/null
              if [ $? -eq 0 ]; then
                  echo "CC=clang++" >> $MAKEFILE
                  CC=clang++
                  CHOSEN_COMPILER="clang"
              fi
          fi
      ;;
  esac

  #
  # Opt in with OPT_WEB_THREADS=1. The page must then be served with cross origin isolation headers, see
  # build/web-serve.py
  #
  if [[ $OPT_WEB_BUILD != "" && ${OPT_WEB_THREADS_BUILD:-} != "" ]]; then
    log_info "Have web threads enabled   : Yes"
    CFLAGS+=" -pthread"
    LDFLAGS+=" -pthread -s PTHREAD_POOL_SIZE=navigator.hardwareConcurrency -s DEFAULT_PTHREAD_STACK_SIZE=655360 -Wno-pthreads-mem-growth"
  fi

  if [[ $OPT_WEB_BUILD != "" ]]; then
    log_info "Have web build enabled     : Yes"
    echo "CC=em++" >> $MAKEFILE
    CC=em++
    CHOSEN_COMPILER="em++"
  fi

  if [[ $CHOSEN_COMPILER = "" ]]; then
      log_err "No compiler found"
      exit 1
  fi

  if [[ $OPT_WEB_BUILD != "" ]]; then
    LDLIBS=
  fi
}

###############################################################################
# Build the makefile
###############################################################################
function build_makefile() 
{
  cat >>$MAKEFILE <<%%
TARGET=$TARGET
CHOSEN_COMPILER=$CHOSEN_COMPILER
CORES=$CORES
CPP_STANDARD=-std=c++26
DSYM=$DSYM
EXE=$EXE
LDLIBS=$LDLIBS
MY_OS_NAME=$MY_OS_NAME
SDL2_INC_PATH=$SDL2_INC_PATH

COMMON_WARNING_FLAGS=-Wall -Wextra -Wpedantic

#
# Additional warnings for uninitialized variables; seem to be gcc only
#
COMMON_WARNING_FLAGS+=-Wuninitialized

#
# When compiling C, give string constants the type const char[length] so that copying the address of
# one into a non-const char * pointer produces a warning. These warnings help you find at compile time
# code that can try to write into a string constant, but only if you have been very careful about using
# const in declarations and prototypes.
#
COMMON_WARNING_FLAGS+=-Wwrite-strings

#
# Warn whenever a local variable or type declaration shadows another variable, parameter.
#
COMMON_WARNING_FLAGS+=-Wshadow

#
# Warn whenever a function parameter is unused aside from its declaration. This option is not enabled by
# -Wunused unless -Wextra is also specified.
#
COMMON_WARNING_FLAGS+=-Wno-unused-parameter

#
# Warn if anything is declared more than once in the same scope, even in cases where multiple declaration is valid and changes nothing.
#
COMMON_WARNING_FLAGS+=-Wredundant-decls

#
# Enable -Wformat plus additional format checks. Currently equivalent to -Wformat -Wformat-nonliteral -Wformat-security -Wformat-y2k.
#
COMMON_WARNING_FLAGS+=-Wformat=2

#
# If -Wformat is specified, also warn if the format string is not a string literal and so cannot be checked, unless the format
# function takes its format arguments as a va_list.
#
COMMON_WARNING_FLAGS+=-Wno-format-nonliteral

#
# Warn when a class has virtual functions and an accessible non-virtual destructor.
#
COMMON_WARNING_FLAGS+=-Wnon-virtual-dtor

#
# Warn when a function declaration hides virtual functions from a base class.
#
COMMON_WARNING_FLAGS+=-Woverloaded-virtual

#
# Warn if the compiler detects paths that trigger erroneous or undefined behavior due to dereferencing
# a null pointer. Only effective when optimizing (and mostly gcc).
#
COMMON_WARNING_FLAGS+=-Wnull-dereference

#
# Warn when a float is implicitly promoted to double.
#
COMMON_WARNING_FLAGS+=-Wdouble-promotion

#
# Warn whenever a pointer is cast such that the required alignment of the target is increased.
#
COMMON_WARNING_FLAGS+=-Wcast-align

#
# Enable all the -Wunused-* warnings. Note that -Wno-unused-parameter above remains in force.
#
COMMON_WARNING_FLAGS+=-Wunused

CLANG_WARNING_FLAGS=

#
# To silence #emded for clang
#
#\$(info \$\$MY_OS_NAME is [\${MY_OS_NAME}])
#ifeq (\$(MY_OS_NAME),Darwin)
CLANG_WARNING_FLAGS+=-Wno-c2x-extensions # needed on macos clang build
#endif

#
# Don't fail if a compiler option is unknown
#
CLANG_WARNING_FLAGS+=-Wno-unknown-warning-option

#
# Additional warnings
#
CLANG_WARNING_FLAGS+=-Wconditional-uninitialized 
CLANG_WARNING_FLAGS+=-Wmaybe-uninitialized
CLANG_WARNING_FLAGS+=-Wuninitialized=verbose

#
# To silence Xcode warning: "variable length arrays are a C99 feature [-Wvla-extension]"?
#
CLANG_WARNING_FLAGS+=-Wno-vla-extension

#
# GCC has some strange bugs with conversions
#
# A warning is generated if the precision of a value may change.
#
CLANG_WARNING_FLAGS+=-Wfloat-conversion

#
# Warn for implicit conversions that may alter a value (e.g. int to char, 64 to 32 bit, float to int).
#
CLANG_WARNING_FLAGS+=-Wconversion

#
# Warn for implicit conversions that may change the sign of an integer value (e.g. int to unsigned).
#
CLANG_WARNING_FLAGS+=-Wsign-conversion
CLANG_WARNING_FLAGS+=-Wshadow
CLANG_WARNING_FLAGS+=-Wcomma
CLANG_WARNING_FLAGS+=-Wextra-semi

#
# Compiler flags for each compiler
#
GCC_COMPILER_WARNINGS=\${CPP_STANDARD} \${GCC_WARNING_FLAGS} \${COMMON_WARNING_FLAGS} $GCC_STACK_CHECK
CLANG_COMPILER_WARNINGS=\${CPP_STANDARD} \${CLANG_WARNING_FLAGS} \${COMMON_WARNING_FLAGS} $GCC_STACK_CHECK

LDFLAGS=$LDFLAGS
%%

    if [[ $CHOSEN_COMPILER = "gcc" ]]; then
        echo "COMPILER_WARNINGS=\$(GCC_COMPILER_WARNINGS)" >> $MAKEFILE
    else
        echo "COMPILER_WARNINGS=\$(CLANG_COMPILER_WARNINGS)" >> $MAKEFILE
    fi
}

###############################################################################
# Some build info
###############################################################################
function build_info()
{
  log_info "OS version                 :" $(uname -a)
  cat /etc/*-release 2>/dev/null
  lsb_release -a 2>/dev/null
  cat /proc/version 2>/dev/null

  log_info "Game version               : $MYVER"
  CC_VER=$( $CC --version | head -1 )
  log_info "Compiler version           :" $CC_VER
  log_info "CFLAGS                     : $CFLAGS"
  log_info "LDFLAGS                    :$LDFLAGS"
  log_info "LDLIBS                     : $LDLIBS"
}

###############################################################################
# Cleanup pre-build
###############################################################################
function build_clean()
{
  #
  # An incremental build is only safe if the compiler and flags are unchanged
  #
  FLAGS_STAMP=../.o/build.flags
  FLAGS_NOW="$($CC --version | head -1; cat $MAKEFILE)"

  if [[ $OPT_INCREMENTAL != "" && -f $FLAGS_STAMP && "$(cat $FLAGS_STAMP)" == "$FLAGS_NOW" ]]; then
    log_info "Incremental build"
  else
    log_info "Cleaning"
    (cd .. ; make clobber) | sed 's/^/  /g'
    # make clobber leaves this behind, and another compiler (e.g. em++) cannot read it
    rm -f precompiled.hpp.gch
  fi

  mkdir -p ../.o
  echo "$FLAGS_NOW" > $FLAGS_STAMP
}

###############################################################################
# Build
###############################################################################
function build_it()
{
  #
  # Useful for debugging
  #
  # cat $MAKEFILE
  log_info "Building..."
  cd ..

  echo USE_PRECOMPILED=yep make -f Makefile $CORES "$@" all
  USE_PRECOMPILED=yep make -f Makefile $CORES "$@" all

  if [ $? -ne 0 ]; then
    log_die "Build failed"
    exit 1
  fi

  log_info "Compiled!"
}

###############################################################################
# Add debug symbols
###############################################################################
function build_create_debug_info()
{
  if [[ $OPT_WEB_BUILD != "" ]]; then
    return
  fi

  case "$MY_OS_NAME" in
  *Darwin*)
      if [[ $OPT_WEB_BUILD = "" ]]; then
        echo dsymutil ./${TARGET} 
        dsymutil ./${TARGET} 
      fi
    ;;
  esac
}

###############################################################################
# Create the release script to push tags
###############################################################################
function create_release_script()
{
  cat >${TARGET}-create-release.sh <<%%
#!/bin/sh
#
# Execute this script to push a new tag
#
%%

  case "$MY_OS_NAME" in
    *MING*|*MSYS*)
      cat >>${TARGET}-create-release.sh <<%%
#
# Clean up the old installs
#
echo \$0: remove old installers
rm *installer${EXE}

#
# Strip the target
#
echo \$0: stripping the target
ls -la ${TARGET}${EXE}
strip ${TARGET}${EXE}
ls -la ${TARGET}${EXE}

%%
      ;;
  esac

  cat >>${TARGET}-create-release.sh <<%%
#
# Update the version
#
echo \$0: updating the version to $MYVER
sed -i "" "s/<version>.*/<version>$MYVER<\/version>/g" build/windows/windows.xml

%%

  case "$MY_OS_NAME" in
    *MING*|*MSYS*)
      cat >>${TARGET}-create-release.sh <<%%
#
# Call installbuilder
#
(cd build/windows/ ; ./windows.sh)

%%
      ;;
  esac

  cat >>${TARGET}-create-release.sh <<%%
#
# All commits since last tag
#
echo \$0: all commits since last tag
git log \$(git describe --tags --abbrev=0)..HEAD --oneline | grep -E "feat:|bug:" | sort +1 -r

#
# Lay a tag
#
echo \$0: laying a tag
git tag -m "tag: $MYVER" -a v$MYVER
git push origin --tags

echo \$0: all done
%%

  chmod +x ${TARGET}-create-release.sh
}

###############################################################################
# Execute unit tests?
###############################################################################
function run_unit_tests()
{
  if [[ $OPT_UNIT_TEST_BUILD != "" ]]; then
      log_info "Running tests:"

      if [[ -f .o/${TARGET}.pdb ]]; then
        cp .o/${TARGET}.pdb .
      fi

      # LSAN_OPTIONS=max_leaks=10 ./${TARGET} --tests --debug --repeat 2
      LSAN_OPTIONS=max_leaks=10 ./${TARGET} --tests --debug
      if [[ $? -ne 0 ]]; then
          if [[ "$APPDATA" != "" ]]; then
            ls -la $APPDATA
            mkdir -p appdata
            cp -r $APPDATA/${TARGET} appdata
          fi

          ls -la
          cat appdata/${TARGET}/stdout.txt
          exit 1
      fi
  fi
}

###############################################################################
# Instructions to start the web server
###############################################################################
function build_finished_web()
{
  cp $TARGET.html index.html
  zip $TARGET.zip index.html $TARGET.wasm $TARGET.js
  echo "  python -m http.server"
  echo "then open localhost:8000"
}

###############################################################################
# Instructions to start the game
###############################################################################
function build_finished()
{
  log_info "Run:"
  if [[ $OPT_WEB_BUILD = "" ]]; then
    echo "  ./${TARGET} --debug           # enable a reasonable level of debugging"
    echo "  ./${TARGET} --debug2          # include level generation debugging"
    echo "  ./${TARGET} --seed weekly     # to play the weekly seed"
    echo "  ./${TARGET} --seed daily      # to play the daily seed"
    echo "  ./${TARGET} --seed someseed   # to play a specific seed"
    echo "  ./${TARGET} --level <n>       # to start at level number <n>"
    echo "  ./${TARGET} --quick-start     # to jump past the initial menus"
    echo "  ./${TARGET} --tests           # to run unit tests"
    echo "  ./${TARGET}                   # to play the game"

    case "$MY_OS_NAME" in
      *MING*|*MSYS*)
          echo "  ./${TARGET}-create-release.sh # to build a release"
          echo "  ./${TARGET}.sh                # to execute on windows"
        ;;
    esac
  else
    build_finished_web
  fi

  rm -f Makefile.bak
}

###############################################################################
# Add build info to the console output on launch
###############################################################################
function build_info_add_for_console()
{
    #
    # If you fail to get tags here, it may be due to shallow cloning
    #
    # git fetch --prune --unshallow --tags
    #
    # Or update the with: depth in github actions
    #

  cat >my_build.tmp <<%%
//
// This is an auto generated file. Do not edit.
//

%%

  ###############################################################################
  # Add compilation flags to the console output on launch
  ###############################################################################
  MY_CFLAGS=$(echo CC:$CC COMPILER_FLAGS:$COMPILER_FLAGS | sed 's/\"//g')
  echo "#define MY_CFLAGS \"$MY_CFLAGS\"" >> my_build.tmp

  MY_LDFLAGS=$(echo $LDFLAGS | sed 's/\"//g')
  echo "#define MY_LDFLAGS \"$MY_LDFLAGS\"" >> my_build.tmp

  MY_LDLIBS=$(echo $LDLIBS | sed 's/\"//g')
  echo "#define MY_LDLIBS \"$MY_LDLIBS\"" >> my_build.tmp

  ###############################################################################
  # Add recent commits to the console output on launch
  ###############################################################################
  cat >>my_build.tmp <<%%
//
// The last n commits. Helps identify the build in the wild.
//
#define MY_COMMITS
#include <string>
#include <initializer_list>
const std::initializer_list< std::string > commits = {
%%

  git log --oneline | head -4 | sed -e 's/\"//g' -e 's/^/\"/' -e 's/$/\",/' >> my_build.tmp

  cat >>my_build.tmp <<%%
};
%%

  ###############################################################################
  # Add recent fixes
  ###############################################################################
  cat >>my_build.tmp <<%%
//
// The last n fixes. Helps identify the build in the wild.
//
#define MY_FIXES
#include <string>
#include <initializer_list>
const std::initializer_list< std::string > fixes = {
%%

  LATEST_VER=$(git describe --tags --abbrev=0)
  git log ${LATEST_VER}..HEAD --oneline | grep -E "feat:|bug:" | sed -e 's/\"//g' -e 's/^/\"/' -e 's/$/\",/' >> my_build.tmp

  cat >>my_build.tmp <<%%
};
%%

  if [[ $OPT_GITHUB_BUILD != "" ]]; then
    cat my_build.tmp

    # echo debug build info
    # echo ================
    # set -x
    # git describe --tags --abbrev=0
    # LATEST_VER=$(git describe --tags --abbrev=0)
    # git log --oneline | head -4 | sed -e 's/\"//g' -e 's/^/\"/' -e 's/$/\",/'
    # git log ${LATEST_VER}..HEAD --oneline | grep -E "feat:|bug:" | sed -e 's/\"//g' -e 's/^/\"/' -e 's/$/\",/'
    # set +x
    echo -
  fi

  replace_if_changed my_build.tmp my_build.hpp
  # cat my_build.hpp 
}

MY_OS_NAME=$(uname)
detect_distro
detect_sdl
build_config_file
build_compiler_flags
build_makefile
get_core_count
build_info
build_clean
build_info_add_for_console
build_it
build_create_debug_info
create_release_script
build_finished
run_unit_tests

exit 0
