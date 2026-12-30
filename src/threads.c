#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <pthread.h>
#include "simulacao.h"

typedef struct {
    const char *nome_texto;
    const char *nome_dicionario;
    const char *metodo;
    FILE *saida;
    pthread_mutex_t *mutex;
    int erro;
} Tarefa;

void *executar_tarefa(void *argumento)
{
    Tarefa *tarefa = argumento;
    Resultado resultado;

    tarefa->erro = executar_dicionario(tarefa->nome_dicionario,
                                       tarefa->nome_texto, &resultado);
    if (tarefa->erro != 0) {
        return NULL;
    }

    // Cada thread espera pela sua vez para escrever a linha.
    int estado = pthread_mutex_lock(tarefa->mutex);
    if (estado != 0) {
        fprintf(stderr, "Erro ao bloquear o mutex: %s\n", strerror(estado));
        tarefa->erro = 1;
        return NULL;
    }

    if (fprintf(tarefa->saida, "%s;%zu;%zu;%zu;%.2f\n",
                tarefa->metodo,
                resultado.palavras_substituidas,
                resultado.caracteres_originais,
                resultado.caracteres_finais,
                resultado.percentagem_poupanca) < 0) {
        perror("Erro de escrita");
        tarefa->erro = 1;
    }

    estado = pthread_mutex_unlock(tarefa->mutex);
    if (estado != 0) {
        fprintf(stderr, "Erro ao libertar o mutex: %s\n", strerror(estado));
        tarefa->erro = 1;
    }

    return NULL;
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

    FILE *saida = fopen(nome_saida, "w");
    if (saida == NULL) {
        perror(nome_saida);
        return 1;
    }

    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    pthread_t threads[3];
    Tarefa tarefas[3];
    int threads_criadas = 0;
    int erro = 0;

    for (int i = 0; i < 3; i++) {
        tarefas[i].nome_texto = nome_texto;
        tarefas[i].nome_dicionario = dicionarios[i];
        tarefas[i].metodo = metodos[i];
        tarefas[i].saida = saida;
        tarefas[i].mutex = &mutex;
        tarefas[i].erro = 0;

        int estado = pthread_create(&threads[i], NULL,
                                    executar_tarefa, &tarefas[i]);
        if (estado != 0) {
            fprintf(stderr, "Erro ao criar thread: %s\n", strerror(estado));
            erro = 1;
            break;
        }

        threads_criadas++;
    }

    for (int i = 0; i < threads_criadas; i++) {
        int estado = pthread_join(threads[i], NULL);
        if (estado != 0) {
            fprintf(stderr, "Erro ao esperar pela thread: %s\n", strerror(estado));
            return 1;
        }

        if (tarefas[i].erro != 0) {
            erro = 1;
        }
    }

    pthread_mutex_destroy(&mutex);

    if (fclose(saida) != 0) {
        perror(nome_saida);
        erro = 1;
    }

    if (erro) {
        return 1;
    }

    printf("As três simulações terminaram. Resultados em %s\n", nome_saida);
    return 0;
}
