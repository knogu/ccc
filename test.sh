#!/bin/bash

assert() {
  expected="$1"
  input="$2"

  /Users/jp31281/ccc/cmake-build-debug/ccc "$input" > tmp.s
  scp ./tmp.s "$user@$host":~/ > /dev/null
  ssh "$user@$host" 'nasm -f elf64 -o a.o tmp.s'
  ssh "$user@$host" 'gcc -o a.out a.o -lm'
  ssh "$user@$host" './a.out'
  actual="$?"

  if [ "$actual" = "$expected" ]; then
    echo "$input => $actual"
  else
    echo "$input => $expected expected, but got $actual"
    exit 1
  fi
}

assert 0 0
assert 42 42

echo OK
