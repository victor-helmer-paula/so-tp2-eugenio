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

typedef struct {
    size_t palavras_substituidas;
    size_t caracteres_originais;
    size_t caracteres_finais;
    double percentagem_poupanca;
} Resultado;

const char *procurar_abreviatura(const Entrada dicionario[],
                                 size_t numero_entradas,
                                 const char *palavra)
{
    for (size_t i = 0; i < numero_entradas; i++) {
        if (strcmp(dicionario[i].palavra, palavra) == 0) {
            return dicionario[i].abreviatura;
        }
    }

    return NULL;
}

int simular_escrita(const Entrada dicionario[], size_t numero_entradas,
                    const char *nome_texto, Resultado *resultado){
    FILE *texto = fopen(nome_texto, "r");
    if (texto == NULL) {
        perror(nome_texto);
        return 1;
    }

    size_t palavras_substituidas = 0;
    size_t caracteres_originais = 0;
    size_t caracteres_poupados = 0;

    wint_t caracter = fgetwc(texto);

    while (caracter != WEOF) {
        if (!iswalpha(caracter)) {
            // Os espaços, a pontuação e as quebras de linha também contam.
            caracteres_originais++;
            caracter = fgetwc(texto);
            continue;
        }

        wchar_t palavra[MAX_LINHA];
        size_t letras_palavra = 0;
        int palavra_completa = 1;

        while (caracter != WEOF && iswalpha(caracter)) {
            caracteres_originais++;

            if (letras_palavra < MAX_LINHA - 1) {
                palavra[letras_palavra] = towlower(caracter);
                letras_palavra++;
            } else {
                palavra_completa = 0;
            }

            caracter = fgetwc(texto);
        }

        if (!palavra_completa) {
            continue;
        }

        palavra[letras_palavra] = L'\0';

        // As palavras do dicionário estão guardadas em UTF-8.
        char palavra_utf8[MAX_LINHA];
        size_t bytes_palavra = wcstombs(palavra_utf8, palavra, MAX_LINHA);

        if (bytes_palavra >= MAX_LINHA) {
            continue;
        }

        const char *abreviatura = procurar_abreviatura(
            dicionario, numero_entradas, palavra_utf8
        );

        if (abreviatura != NULL) {
            size_t letras_abreviatura = mbstowcs(NULL, abreviatura, 0);

            if (letras_abreviatura == (size_t)-1) {
                fprintf(stderr, "Abreviatura inválida em UTF-8: %s\n", abreviatura);
                fclose(texto);
                return 1;
            }

            palavras_substituidas++;
            caracteres_poupados += letras_palavra - letras_abreviatura;
        }
    }

    if (ferror(texto)) {
        perror(nome_texto);
        fclose(texto);
        return 1;
    }

    fclose(texto);

    size_t caracteres_finais = caracteres_originais - caracteres_poupados;
    double percentagem_poupanca = 0.0;

    if (caracteres_originais > 0) {
        percentagem_poupanca = 100.0 * caracteres_poupados / caracteres_originais;
    }

    resultado->palavras_substituidas = palavras_substituidas;
    resultado->caracteres_originais = caracteres_originais;
    resultado->caracteres_finais = caracteres_finais;
    resultado->percentagem_poupanca = percentagem_poupanca;

    return 0;
}

int executar_dicionario(const char *nome_dicionario, const char *nome_texto,
                        Resultado *resultado)
{

    FILE *ficheiro_dicionario = fopen(nome_dicionario, "r");
    if (ficheiro_dicionario == NULL) {
        perror(nome_dicionario);
        return 1;
    }

    Entrada *dicionario = NULL;
    size_t numero_entradas = 0;
    size_t capacidade = 0;
    char linha[MAX_LINHA];
    int erro = 0;

    while (fgets(linha, MAX_LINHA, ficheiro_dicionario) != NULL) {
        if (strchr(linha, '\n') == NULL && !feof(ficheiro_dicionario)) {
            fprintf(stderr, "Linha %zu demasiado longa.\n", numero_entradas + 1);
            erro = 1;
            break;
        }

        linha[strcspn(linha, "\r\n")] = '\0';

        char *tabulacao = strchr(linha, '\t');
        if (tabulacao == NULL) {
            fprintf(stderr, "Falta a tabulação na linha %zu.\n", numero_entradas + 1);
            erro = 1;
            break;
        }

        *tabulacao = '\0';
        const char *abreviatura = linha;
        const char *palavra = tabulacao + 1;

        if (numero_entradas == capacidade) {
            size_t nova_capacidade = 32;

            if (capacidade > 0) {
                nova_capacidade = capacidade * 2;
            }

            Entrada *novo_espaco = realloc(dicionario, nova_capacidade * sizeof(Entrada));
            if (novo_espaco == NULL) {
                perror("Erro de memória");
                erro = 1;
                break;
            }

            dicionario = novo_espaco;
            capacidade = nova_capacidade;
        }

        strcpy(dicionario[numero_entradas].abreviatura, abreviatura);
        strcpy(dicionario[numero_entradas].palavra, palavra);
        numero_entradas++;
    }

    if (ferror(ficheiro_dicionario)) {
        perror(nome_dicionario);
        erro = 1;
    }

    fclose(ficheiro_dicionario);

    if (!erro) {
        erro = simular_escrita(dicionario, numero_entradas, nome_texto, resultado);
    }

    free(dicionario);
    return erro;
}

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
