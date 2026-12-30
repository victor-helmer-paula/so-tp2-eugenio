
#!/bin/bash
set -e
export LC_ALL=C.UTF-8

teste="dados/teste.txt"
contracao="dicionarios/abreviaturas_contracao.txt"
truncagem="dicionarios/abreviaturas_truncagem.txt"
metodo3="dicionarios/abreviaturas_metodo3.txt"
tempos="resultados/tempos.csv"

mkdir -p resultados
echo "versao;ronda;segundos" > "$tempos"

medir() {
    local versao="$1"
    shift
    /usr/bin/time -f "$versao;$ronda;%e" -a -o "$tempos" "$@" > /dev/null
}

for ronda in {1..10}; do
    echo "Ronda $ronda de 10"

    medir scripts bash scripts/executar_simulacoes.sh \
        "$teste" resultados/scripts.txt

    medir sequencial ./sequencial \
        "$teste" "$contracao" "$truncagem" "$metodo3" resultados/sequencial.txt

    medir processos ./processos \
        "$teste" "$contracao" "$truncagem" "$metodo3" resultados/processos.txt

    medir threads ./threads \
        "$teste" "$contracao" "$truncagem" "$metodo3" resultados/threads.txt
done
