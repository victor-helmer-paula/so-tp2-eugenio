#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINHA 1024

typedef struct {
    char palavra[MAX_LINHA];
    char abreviatura[MAX_LINHA];
} Entrada;

const char *procurar(const Entrada dicionario[], size_t total, const char *palavra)
{
    for (size_t i = 0; i < total; i++) {
        if (strcmp(dicionario[i].palavra, palavra) == 0) {
            return dicionario[i].abreviatura;
        }
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Uso: %s dicionario.txt palavra\n", argv[0]);
        return 1;
    }

    FILE *ficheiro = fopen(argv[1], "r");
    if (ficheiro == NULL) {
        perror(argv[1]);
        return 1;
    }

    Entrada *dicionario = NULL;
    size_t total = 0;
    size_t capacidade = 0;
    char linha[MAX_LINHA];
    int erro = 0;

    while (fgets(linha, sizeof linha, ficheiro) != NULL) {
        if (strchr(linha, '\n') == NULL && !feof(ficheiro)) {
            fprintf(stderr, "Linha %zu demasiado longa.\n", total + 1);
            erro = 1;
            break;
        }

        linha[strcspn(linha, "\r\n")] = '\0';

        char *tab = strchr(linha, '\t');
        if (tab == NULL) {
            fprintf(stderr, "Falta a tabulação na linha %zu.\n", total + 1);
            erro = 1;
            break;
        }
        *tab = '\0';

        if (total == capacidade) {
            size_t nova_capacidade = capacidade == 0 ? 32 : capacidade * 2;
            Entrada *novo = realloc(dicionario, nova_capacidade * sizeof *novo);
            if (novo == NULL) {
                perror("Erro de memória");
                erro = 1;
                break;
            }
            dicionario = novo;
            capacidade = nova_capacidade;
        }

        // Guardamos uma cópia antes de ler a linha seguinte.
        strcpy(dicionario[total].abreviatura, linha);
        strcpy(dicionario[total].palavra, tab + 1);
        total++;
    }

    if (ferror(ficheiro)) {
        perror("Erro de leitura");
        erro = 1;
    }
    fclose(ficheiro);

    if (!erro) {
        const char *abreviatura = procurar(dicionario, total, argv[2]);
        if (abreviatura != NULL) {
            printf("%s -> %s\n", argv[2], abreviatura);
        } else {
            printf("Palavra não encontrada: %s\n", argv[2]);
        }
    }

    free(dicionario);
    return erro;
}
