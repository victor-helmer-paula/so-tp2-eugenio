#include <stdio.h>
#include <locale.h>
#include "simulacao.h"


int main(int argc, char *argv[])
{
    if (argc != 6) {
        fprintf(stderr,
                "Uso: %s texto.txt contracao.txt truncagem.txt metodo3.txt saida.txt\n",
                argv[0]);
        return 1;
    }

    if (setlocale(LC_CTYPE, "C.UTF-8") == NULL) {
        fprintf(stderr, "Não foi possível ativar C.UTF-8.\n");
        return 1;
    }

    const char *nome_texto = argv[1];
    const char *dicionarios[] = {argv[2], argv[3], argv[4]};
    const char *metodos[] = {"contracao", "truncagem", "metodo3"};
    const char *nome_saida = argv[5];
    Resultado resultados[3];

    for (int i = 0; i < 3; i++) {
        if (executar_dicionario(dicionarios[i], nome_texto, &resultados[i]) != 0) {
            return 1;
        }
    }

    FILE *saida = fopen(nome_saida, "w");
    if (saida == NULL) {
        perror(nome_saida);
        return 1;
    }

    for (int i = 0; i < 3; i++) {
        if (fprintf(saida, "%s;%zu;%zu;%zu;%.2f\n",
                    metodos[i],
                    resultados[i].palavras_substituidas,
                    resultados[i].caracteres_originais,
                    resultados[i].caracteres_finais,
                    resultados[i].percentagem_poupanca) < 0) {
            perror(nome_saida);
            fclose(saida);
            return 1;
        }
    }

    if (fclose(saida) != 0) {
        perror(nome_saida);
        return 1;
    }

    return 0;
}
