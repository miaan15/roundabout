#!/bin/sh
set -e

abs_dir="$(pwd -W 2>/dev/null || pwd)"
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) exe=".exe" ;;
  *)                    exe="" ;;
esac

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

if [ ! -e "$tcc" ]; then
  echo "Config not found; run \"./config\""
  exit 1
fi

for opt do
  case "$opt" in
  --help|-h)
    "$tcc" --help
    exit 0
  ;;
  *)
  ;;
  esac
done

cflags="$@"
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT)
    cflags="$cflags -I$src_dir -B$tcc_dir/win32 -I$tcc_dir/include -L$tcc_dir -I$vkh_dir/include"
    ldflags="-lvulkan-1"
    name="$name.exe"
  ;;
  *)
    cflags="$cflags -I$src_dir -I$tcc_dir/include -B$tcc_dir -I$vkh_dir/include"
    ldflags="-lvulkan"
  ;;
esac

cmd="$tcc $cflags -o $name $main_src $ldflags"

echo "$cmd"
$cmd
