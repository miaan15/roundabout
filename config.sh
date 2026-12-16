#!/bin/sh

abs_dir="$(pwd -W 2>/dev/null || pwd)"
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) exe=".exe" ;;
  *)                    exe="" ;;
esac

tcc_repo="https://repo.or.cz/tinycc.git"
tcc_ver="mob"
tcc_name="tinycc"
tcc_dir="$abs_dir/$tcc_name"
tcc="$tcc_dir/tcc$exe"

vkh_repo="https://github.com/KhronosGroup/Vulkan-Headers.git"
vkh_ver="v1.4.371"
vkh_name="Vulkan_Headers"
vkh_dir="$abs_dir/$vkh_name"

glsl_repo="https://github.com/KhronosGroup/glslang.git"
glsl_ver="16.7.0"
glsl_name="glslang"
glsl_dir="$abs_dir/$glsl_name"
glsl="$glsl_dir/build/StandAlone/glslang$exe"

clean=

for opt do
  case "$opt" in
  --clean)
    clean=yes
  ;;
  *)
    echo "hel nah, something wrong about your opts"
    exit 1
  ;;
  esac
done

config() {
  # tinycc
  echo "Doing $tcc_name..."
  ok_tcc=1

  if [ ! -e "$tcc_dir" ]; then
    echo "Cloning $tcc_name..."
    if ! ( git clone --depth=1 --branch "$tcc_ver" "$tcc_repo" ); then
      ok_tcc=
    fi
  fi

  if [ -n "$ok_tcc" ] && [ ! -e "$tcc_dir/config.mak" ]; then
    echo "Configuring $tcc_name..."
    cd "$tcc_dir"
    if ! ( ./configure ); then
      ok_tcc=
    fi
    cd ..
  fi

  if [ -n "$ok_tcc" ] && [ ! -e "$tcc" ]; then
    echo "Building $tcc_name..."
    if ! ( make -C "$tcc_dir" ); then
      ok_tcc=
    fi
  fi

  if [ -n "$ok_tcc" ]; then
    echo "Ok $tcc_name"
  else
    echo "Error while doing $tcc_name"
    exit 1
  fi

  # Vulkan_Headers
  echo "Doing $vkh_name..."
  ok_vkh=1

  if [ ! -e "$vkh_dir" ]; then
    echo "Cloning $vkh_name..."
    if ! ( git clone --depth=1 --branch "$vkh_ver" "$vkh_repo" "$vkh_dir" ); then
      ok_vkh=
    fi
  fi

  if [ -n "$ok_vkh" ] && [ -e "$vkh_dir/include/vulkan/vulkan_core.h" ]; then
    echo "Ok $vkh_name"
  else
    echo "Error while doing $vkh_name"
    exit 1
  fi

  # glslang
  echo "Doing $glsl_name..."
  ok_glsl=1

  if [ ! -e "$glsl_dir" ]; then
    echo "Cloning $glsl_name..."
    if ! ( git clone --depth=1 --branch "$glsl_ver" "$glsl_repo" "$glsl_dir" ); then
      ok_glsl=
    fi
  fi

  if [ -n "$ok_glsl" ] && [ ! -e "$glsl_dir/build/CMakeCache.txt" ]; then
    echo "Configuring $glsl_name..."
    if ! (cmake -S "$glsl_dir" -B "$glsl_dir/build" \
            -DCMAKE_BUILD_TYPE=Release \
            -DENABLE_OPT=OFF \
            -DENABLE_HLSL=OFF \
            -DBUILD_TESTING=OFF \
            -DENABLE_GLSLANG_BINARIES=ON \
            -DBUILD_SHARED_LIBS=OFF); then
      ok_glsl=
    fi
  fi

  if [ -n "$ok_glsl" ] && [ ! -e "$glsl" ]; then
    echo "Building $glsl_name..."
    if ! ( cmake --build "$glsl_dir/build" --target glslang-standalone -j ); then
      ok_glsl=
    fi
  fi

  if [ -n "$ok_glsl" ]; then
    echo "Ok $glsl_name"
  else
    echo "Error while doing $glsl_name"
    exit 1
  fi

  # clangd
  if [ ! -e ".clangd" ]; then
    echo "Generating .clangd..."

    case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
      cat > .clangd <<EOF
CompileFlags:
  Add:
    - -xc
    - -std=c99
    - -nostdinc
    - -fno-builtin
    - -D__NO_ISOCEXT
    - -isystem
    - $tcc_dir/include
    - -isystem
    - $tcc_dir/win32/include
    - -isystem
    - $tcc_dir/win32/include/winapi
    - -isystem
    - $vkh_dir/include
    - -I
    - $dir/src

Diagnostics:
  UnusedIncludes: None
EOF
    ;;
    *)
      cat > .clangd <<EOF
CompileFlags:
  Add:
    - -xc
    - -std=c99
    - -fno-builtin
    - -D__NO_ISOCEXT
    - -isystem
    - $tcc_dir/include
    - -isystem
    - $vkh_dir/include
    - -I
    - src

Diagnostics:
  UnusedIncludes: None
EOF
    ;;
    esac
  fi
  echo "Ok .clangd"

  echo "Ok Config"
  exit 0
}

clean() {
  echo "Cleaning..."

  # tinycc
  if [ -e "$tcc_dir" ]; then
    cd "$tcc_dir"
    git clean -fdX
    cd ..
  fi

  # Vulkan_Headers
  if [ -e "$vkh_dir" ]; then
    cd "$vkh_dir"
    git clean -fdX
    cd ..
  fi

  # glslang
  if [ -e "$glsl_dir" ]; then
    cd "$glsl_dir"
    git clean -fdX
    cd ..
  fi

  # clangd
  rm -f .clangd

  echo "Ok cleaning..."

  exit 0
}

if [ -n "$clean" ]; then
  clean
fi

config
