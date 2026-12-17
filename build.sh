#!/bin/sh
set -e

orig_dir="$(pwd)"
abs_dir="$(cd "$(dirname "$0")" && pwd)"
cd "$abs_dir"
trap 'cd "$orig_dir"' EXIT

case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) exe=".exe" ;;
  *)                    exe="" ;;
esac

cc=$(command -v clang || command -v gcc)

tcc_dir="tinycc"
tcc="./$tcc_dir/tcc$exe"

vkh_dir="Vulkan_Headers"

glsl_dir="glslang"
glsl="./$glsl_dir/build/StandAlone/glslang$exe"

name="roundabout"
main_src="main.c"

src_dir="src"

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
