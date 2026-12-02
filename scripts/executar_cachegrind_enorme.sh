#!/usr/bin/env bash
set -e
set -o pipefail

cd -- "$(dirname -- "$0")/.."

PASTA="resultados_cachegrind/enorme_omp"
mkdir -p "$PASTA"
rm -f "$PASTA"/cachegrind.out* "$PASTA"/cg_annotate.txt

g++ -std=c++17 -O2 -g -fopenmp solver.cpp -o solver_omp

valgrind --tool=cachegrind \
    --cache-sim=yes \
    --branch-sim=yes \
    --cachegrind-out-file="$PASTA/cachegrind.out" \
    --log-file="$PASTA/valgrind.log" \
    ./solver_omp enorme/f1.cnf enorme/f2_equivalente.cnf \
    > "$PASTA/saida.txt"

ls -la "$PASTA"

cg_annotate "$PASTA/cachegrind.out" \
    > "$PASTA/cg_annotate.txt"

echo "Resultados em $PASTA"