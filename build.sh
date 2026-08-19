#!/bin/bash

libs=-luser32

clang src/main.cpp -o celeste.exe $libs
