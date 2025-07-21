#!/bin/bash

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_MAKE_PROGRAM=ninja -G Ninja -S $DIR -B "$DIR/cmake-build-debug"

assert() {
  expected="$1"
  input="$2"

  "$DIR/cmake-build-debug/ccc" "$input" > tmp.s
  scp ./tmp.s "$user@$host":~/ > /dev/null
  ssh "$user@$host" 'nasm -f elf64 -o a.o tmp.s && gcc -o a.out a.o -lm && ./a.out'
  actual="$?"

  if [ "$actual" = "$expected" ]; then
    echo "$input => $actual"
  else
    echo "$input => $expected expected, but got $actual"
    exit 1
  fi
}

assert 0 '0==1'
assert 1 '42==42'
assert 1 '0!=1'
assert 0 '42!=42'

#assert 1 '0<1'
#assert 0 '1<1'
#assert 0 '2<1'
#assert 1 '0<=1'
#assert 1 '1<=1'
#assert 0 '2<=1'
#
#assert 1 '1>0'
#assert 0 '1>1'
#assert 0 '1>2'
#assert 1 '1>=0'
#assert 1 '1>=1'
#assert 0 '1>=2'

assert 10 '-10+20'
assert 10 '- -10'
assert 10 '- - +10'

assert 0 0
assert 42 42
assert 21 '5+20-4'
assert 41 ' 12 + 34 - 5 '
assert 47 '5+6*7'
assert 15 '5*(9-6)'
assert 4 '(3+5)/2'

echo OK
