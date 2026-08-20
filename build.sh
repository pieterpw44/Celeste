#!/bin/bash

libs=-luser32

clang++ -g src/main.cpp -o celeste.exe $libs
