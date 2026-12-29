#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <locale.h>
#include <wchar.h>
#include <wctype.h>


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


int contar_substituicoes(const Entrada dicionario[], size_t total,
                         const char *nome_texto)
{
    FILE *texto = fopen(nome_texto, "r");
    if (texto == NULL) {
        perror(nome_texto);
        return 1;
    }

    size_t substituicoes = 0;
    size_t originais = 0;
    size_t poupados = 0;


    wint_t c = fgetwc(texto);

    while (c != WEOF) {
        if (!iswalpha(c)) {
    originais++;
    c = fgetwc(texto);
    continue;
    }

        wchar_t palavra[MAX_LINHA];
        size_t tamanho = 0;
        int cabe = 1;

        while (c != WEOF && iswalpha(c)) {
            originais++;
            if (tamanho < MAX_LINHA - 1) {
                palavra[tamanho++] = towlower(c);
            } else {
                cabe = 0;
            }
            c = fgetwc(texto);
        }

        if (cabe) {
            palavra[tamanho] = L'\0';

            // O dicionário guarda as palavras em UTF-8.
            char chave[MAX_LINHA];
            size_t bytes = wcstombs(chave, palavra, sizeof chave);

            if (bytes < sizeof chave) {
    const char *abreviatura = procurar(dicionario, total, chave);

    if (abreviatura != NULL) {
        size_t letras_abrev = mbstowcs(NULL, abreviatura, 0);
        if (letras_abrev == (size_t)-1) {
            fprintf(stderr, "Abreviatura inválida em UTF-8: %s\n", abreviatura);
            fclose(texto);
            return 1;
        }

        substituicoes++;
        poupados += tamanho - letras_abrev;
    }
}
        }
    }

    if (ferror(texto)) {
        perror(nome_texto);
        fclose(texto);
        return 1;
    }

    fclose(texto);


    size_t depois = originais - poupados;

    double percentagem = 0.0;

    if (originais > 0) {
        percentagem = 100.0 * poupados / originais;
    }

    printf("Palavras substituídas: %zu\n", substituicoes);
    printf("Caracteres originais: %zu\n", originais);
    printf("Caracteres após substituição: %zu\n", depois);
    printf("Poupança: %.2f%%\n", percentagem);


    return 0;
}



int main(int argc, char *argv[])
{
if (argc != 3) {
    fprintf(stderr, "Uso: %s dicionario.txt texto.txt\n", argv[0]);
    return 1;
}

if (setlocale(LC_CTYPE, "C.UTF-8") == NULL) {
    fprintf(stderr, "Não foi possível ativar C.UTF-8.\n");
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
    erro = contar_substituicoes(dicionario, total, argv[2]);
}

    free(dicionario);
    return erro;
}
