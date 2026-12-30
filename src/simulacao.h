#ifndef SIMULACAO_H
#define SIMULACAO_H

#include <stddef.h>

typedef struct {
    size_t palavras_substituidas;
    size_t caracteres_originais;
    size_t caracteres_finais;
    double percentagem_poupanca;
} Resultado;

int executar_dicionario(const char *nome_dicionario, const char *nome_texto,
                        Resultado *resultado);

#endif
