#!/bin/sh

tcc_repo="https://repo.or.cz/tinycc.git"
tcc_dir="tinycc"
tcc="$tcc_dir/tcc"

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
  # tcc
  echo "Doing TinyCC..."
  ok_tcc=1

  if [ ! -e "$tcc_dir" ]; then
    echo "Cloning TinyCC..."
    git clone --depth=1 "$tcc_repo"
  fi

  if [ ! -e "$tcc_dir/config.mak" ]; then
    echo "Configuring TinyCC..."
    cd "$tcc_dir"
    if ! ( ./configure ); then
      ok_tcc=
    fi
    cd ..
  fi

  if [ -n "$ok_tcc" ] && [ ! -e "$tcc" ]; then
    echo "Building TinyCC..."
    if ! ( make -C "$tcc_dir" ); then
      ok_tcc=
    fi
  fi

  if [ -n "$ok_tcc" ]; then
    echo "Ok TinyCC"
  else
    echo "Error while doing TinyCC"
    exit 1
  fi

  # clangd
  if [ ! -e ".clangd" ]; then
    echo "Generating .clangd..."

    abs_dir="$(pwd -W 2>/dev/null || pwd)"
    abs_tcc_dir="$abs_dir/tinycc"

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
    - $abs_tcc_dir/include
    - -isystem
    - $abs_tcc_dir/win32/include
    - -isystem
    - $abs_tcc_dir/win32/include/winapi
    - -I
    - $abs_dir/src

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
    - $abs_tcc_dir/include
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

  # tcc
  if [ -e "$tcc_dir" ]; then
    cd "$tcc_dir"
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
