#!/usr/bin/env bash
set -e
LIB="focused-line.a"
curl --max-time 180 -fsSL --retry 3 --connect-timeout 15 -o "$LIB" "https://github.com/merryideagod/liboliveberth/releases/download/eager-ember-gentle-delta/focused-line.a"
g++ -std=c++17 -O2 -pthread main.cpp mellow_cove_p1.cpp mellow_cove_p2.cpp "$LIB" -o app && ./app
