#!/bin/bash
set -e
export LC_ALL=C

awk -F';' '
NR > 1 {
    versao = $1
    tempo = $3

    if (contagem[versao] == 0 || tempo < minimo[versao])
        minimo[versao] = tempo

    if (contagem[versao] == 0 || tempo > maximo[versao])
        maximo[versao] = tempo

    soma[versao] += tempo
    contagem[versao]++
}
END {
    print "versao;execucoes;media_s;minimo_s;maximo_s"
    for (versao in contagem)
        printf "%s;%d;%.3f;%.2f;%.2f\n", versao, contagem[versao],
               soma[versao] / contagem[versao], minimo[versao], maximo[versao]
}' resultados/tempos.csv > resultados/resumo_tempos.csv
