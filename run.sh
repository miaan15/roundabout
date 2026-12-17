#!/bin/sh
set -e

orig_dir="$(pwd)"
abs_dir="$(cd "$(dirname "$0")" && pwd)"
cd "$abs_dir"
trap 'cd "$orig_dir"' EXIT

name="roundabout"

build_args=""
while [ "$#" -gt 0 ]; do
  case "$1" in
    --) shift; break
    ;;
    *) build_args="$build_args $1"; shift
    ;;
  esac
done

./build.sh $build_args

cmd="./$name"
[ "$1" = "-gdb" ] && cmd="gdb $cmd"

echo "$cmd"
$cmd
