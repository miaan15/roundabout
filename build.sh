#!/bin/sh
set -e

tcc_dir="tinycc"
tcc="$tcc_dir/tcc"

name="roundabout"
main_src="main.c"
src_dir="src"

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

cflags="$@ -I$src_dir"
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT)
    cflags="$cflags -B$tcc_dir/win32 -I$tcc_dir/include -L$tcc_dir"
    name="$name.exe"
  ;;
  *)
    cflags="$cflags -B$tcc_dir"
  ;;
esac

cmd="$tcc $cflags -o $name $main_src"

echo "$cmd"
$cmd
