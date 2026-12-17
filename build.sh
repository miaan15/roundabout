#!/bin/sh
set -e

abs_dir="$(pwd -W 2>/dev/null || pwd)"
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) exe=".exe" ;;
  *)                    exe="" ;;
esac

cc=$(command -v clang || command -v gcc)

tcc_name="tinycc"
tcc_dir="$abs_dir/$tcc_name"
tcc="$tcc_dir/tcc$exe"

vkh_name="Vulkan_Headers"
vkh_dir="$abs_dir/$vkh_name"

glsl_name="glslang"
glsl_dir="$abs_dir/$glsl_name"
glsl="$glsl_dir/build/StandAlone/glslang$exe"

name="roundabout"
main_src="$abs_dir/main.c"

src_dir="$abs_dir/src"

check=

if [ ! -e "$tcc" ]; then
  echo "Config not found; run \"./config\""
  exit 1
fi

cflags=

for opt do
  case "$opt" in
  --help|-h)
    "$tcc" --help
    exit 0
  ;;
  --check)
    check=1
  ;;
  *)
    cflags="$cflags $opt"
    break;
  ;;
  esac
done

case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT)
    cflags="$cflags -I$src_dir -B$tcc_dir/win32 -I$tcc_dir/include -L$tcc_dir -I$vkh_dir/include"
    ldflags="-lvulkan-1 -luser32"
    name="$name.exe"
  ;;
  *)
    cflags="$cflags -I$src_dir -I$tcc_dir/include -B$tcc_dir -I$vkh_dir/include"
    ldflags="-lvulkan"
  ;;
esac

cmd="$tcc $cflags -o $name $main_src $ldflags"

if [ -n "$check" ]; then
  check_cmd="$cc -fsyntax-only -Wall -Wextra -Wconversion -Wno-sign-conversion -Wno-sign-compare -Wno-unused-function -Wno-implicit-float-conversion $cflags -o $name $main_src"

  echo "$check_cmd"
  $check_cmd
fi

echo "$cmd"
$cmd
