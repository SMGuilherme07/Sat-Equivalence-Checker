#!/usr/bin/env bash
set -e

# Vai para a raiz do projeto.
cd -- "$(dirname -- "$0")/.."

mkdir -p resultados_heaptrack/enorme

PASTA="resultados_heaptrack/enorme"
mkdir -p "$PASTA"
rm -f "$PASTA"/heaptrack_enorme.*

g++ -std=c++17 -O2 -g solver.cpp -o solver

heaptrack -o "$PASTA/heaptrack_enorme" \
    ./solver enorme/f1.cnf enorme/f2_equivalente.cnf \
    > "$PASTA/saida.txt" \
    2> "$PASTA/erro.txt"

heaptrack -o resultados_heaptrack/enorme/heaptrack_enorme \
    ./solver enorme/f1.cnf enorme/f2_equivalente.cnf \
    > resultados_heaptrack/enorme/saida.txt