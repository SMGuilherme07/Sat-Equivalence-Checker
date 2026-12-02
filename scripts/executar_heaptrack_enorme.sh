#!/usr/bin/env bash
set -e

cd -- "$(dirname -- "$0")/.."

PASTA="resultados_heaptrack/enorme_omp"
mkdir -p "$PASTA"
rm -f "$PASTA"/heaptrack_enorme_omp.*

g++ -std=c++17 -O2 -g -fopenmp solver.cpp -o solver_omp

ulimit -s unlimited

heaptrack -o "$PASTA/heaptrack_enorme_omp" \
    ./solver_omp enorme/f1.cnf enorme/f2_equivalente.cnf \
    > "$PASTA/saida.txt" \
    2> "$PASTA/erro.txt"

DADOS=$(ls "$PASTA"/heaptrack_enorme_omp.*)

heaptrack_print "$DADOS" > "$PASTA/heaptrack_print.txt"
heaptrack_print -F "$PASTA/stacks.txt" "$DADOS" > /dev/null

echo "Resultados em $PASTA"