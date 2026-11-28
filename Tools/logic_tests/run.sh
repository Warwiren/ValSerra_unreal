#!/usr/bin/env bash
# Compile et exécute les tests de logique pure (sans Unreal).
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
CXX="${CXX:-clang++}"
"$CXX" -std=c++17 -Wall -Wextra -Werror -O1 -o build/test_logic test_logic.cpp
./build/test_logic
