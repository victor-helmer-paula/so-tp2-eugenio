#!/bin/bash
set -e

if [ "$#" -ne 2 ]; then
    echo "Uso: $0 ficheiro_de_teste ficheiro_de_resultados" >&2
    exit 1
fi

teste="$1"
saida="$2"

# Guarda uma linha por dicionário.
{
    bash scripts/simulacao.sh dicionarios/abreviaturas_contracao.txt "$teste"
    bash scripts/simulacao.sh dicionarios/abreviaturas_truncagem.txt "$teste"
    bash scripts/simulacao.sh dicionarios/abreviaturas_metodo3.txt "$teste"
} > "$saida"
