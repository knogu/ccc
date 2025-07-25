#!/bin/bash

scp ./*.{c,h} test.sh CMakeLists.txt "$user@$host":~/
ssh "$user@$host" 'rm -rf ~/build && cmake -S . -B build && cmake --build build && ./test.sh'
