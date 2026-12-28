#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Uso: %s dicionario.txt\n", argv[0]);
        return 1;
    }

    FILE *ficheiro = fopen(argv[1], "r");
    if (ficheiro == NULL) {
        perror(argv[1]);
        return 1;
    }

    char linha[1024];
    int entradas = 0;

    while (fgets(linha, sizeof linha, ficheiro) != NULL) {
        if (strchr(linha, '\n') == NULL && !feof(ficheiro)) {
            fprintf(stderr, "Linha %d demasiado longa.\n", entradas + 1);
            fclose(ficheiro);
            return 1;
        }

        linha[strcspn(linha, "\r\n")] = '\0';

char *tab = strchr(linha, '\t');
if (tab == NULL) {
    fprintf(stderr, "Falta a tabulação na linha %d.\n", entradas + 1);
    fclose(ficheiro);
    return 1;
}

// A palavra começa logo depois da tabulação.
*tab = '\0';
char *abreviatura = linha;
char *palavra = tab + 1;

if (entradas == 0) {
    printf("Abreviatura: %s\n", abreviatura);
    printf("Palavra completa: %s\n", palavra);
}

        entradas++;
    }



    if (ferror(ficheiro)) {
        perror("Erro de leitura");
        fclose(ficheiro);
        return 1;
    }

    fclose(ficheiro);
    printf("Entradas lidas: %d\n", entradas);
    return 0;
}
