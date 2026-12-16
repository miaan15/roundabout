#!/bin/sh
set -e

tcc_dir="tinycc"
tcc="$tcc_dir/tcc"

name="roundabout"
main_src="main.c"
src_dir="src"

abs_dir="$(pwd -W 2>/dev/null || pwd)"

abs_src_dir="$abs_dir/$src_dir"
abs_tcc_dir="$abs_dir/$tcc_dir"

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
    cflags="$cflags -I$abs_src_dir -B$abs_tcc_dir/win32 -I$abs_tcc_dir/include -L$abs_tcc_dir"
    name="$name.exe"
  ;;
  *)
    cflags="$cflags -I$abs_src_dir -I$abs_tcc_dir/include -B$abs_tcc_dir"
  ;;
esac

cmd="$tcc $cflags -o $name $main_src"

echo "$cmd"
$cmd
