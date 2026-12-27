#!/bin/bash
export LC_ALL=C.UTF-8

if [[ $# -ne 2 || ! -f "$1" || ! -f "$2" ]]; then
    echo "Uso: $0 dicionario.txt teste.txt" >&2
    exit 1
fi

total=$(wc -m < "$2")



metodo=$(basename "$1" .txt)
metodo=${metodo#abreviaturas_}
gawk -F '\t' -v total="$total" -v metodo="$metodo" '

ARGIND == 1 {
    abreviatura[$2] = $1
    next
}
{
    linha = $0
    while (match(linha, /[[:alpha:]]+/)) {
        palavra = substr(linha, RSTART, RLENGTH)
        chave = tolower(palavra)

        if (chave in abreviatura) {
            substituidas++
            poupados += length(palavra) - length(abreviatura[chave])
        }

        linha = substr(linha, RSTART + RLENGTH)
    }
}
END {
    depois = total - poupados
    percentagem = 0
    if (total > 0)
        percentagem = 100 * poupados / total


    printf "%s;%d;%d;%d;%.2f\n", metodo, substituidas, total, depois, percentagem
}' "$1" "$2"
