#!/bin/bash

libs="-luser32 -lopengl32 -lgdi32"
warnings = "-Wno-writeable-strings -Wno-format-security -Wdeprecated-declarations"
includes="-Ithird_party -Ithird_party/Include"

clang++ $includes -g src/main.cpp -o celeste.exe $libs $warnings
