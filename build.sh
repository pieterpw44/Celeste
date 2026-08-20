#!/bin/bash

libs="-luser32 -lopengl32 -lgdi32"
includes="-Ithird_party -Ithird_party/Include"

clang++ $includes -g src/main.cpp -o celeste.exe $libs
