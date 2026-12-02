#!/usr/bin/env bash
set -e
set -o pipefail

cd -- "$(dirname -- "$0")/.."

PASTA="resultados_callgrind/enorme_omp"
mkdir -p "$PASTA"
rm -f "$PASTA"/callgrind.out* "$PASTA"/grafo_callgrind.png

g++ -std=c++17 -O2 -g -fopenmp solver.cpp -o solver_omp

valgrind --tool=callgrind \
    --callgrind-out-file="$PASTA/callgrind.out" \
    --log-file="$PASTA/valgrind.log" \
    ./solver_omp enorme/f1.cnf enorme/f2_equivalente.cnf \
    > "$PASTA/saida.txt"

ls -la "$PASTA"

callgrind_annotate --auto=yes --inclusive=yes "$PASTA/callgrind.out" \
    > "$PASTA/callgrind_annotate.txt"

gprof2dot -f callgrind -n 0.5 -e 0.1 "$PASTA/callgrind.out" \
    | dot -Tpng -o "$PASTA/grafo_callgrind.png"

echo "Resultados em $PASTA"