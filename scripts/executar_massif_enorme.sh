#!/usr/bin/env bash
set -e
set -o pipefail

cd -- "$(dirname -- "$0")/.."

PASTA="resultados_massif/enorme"
mkdir -p "$PASTA"
rm -f "$PASTA"/massif.out* "$PASTA"/ms_print.txt

g++ -std=c++17 -O2 -g solver.cpp -o solver

valgrind --tool=massif \
    --time-unit=ms \
    --massif-out-file="$PASTA/massif.out" \
    --log-file="$PASTA/valgrind.log" \
    ./solver enorme/f1.cnf enorme/f2_equivalente.cnf \
    > "$PASTA/saida.txt"

ms_print "$PASTA/massif.out" > "$PASTA/ms_print.txt"