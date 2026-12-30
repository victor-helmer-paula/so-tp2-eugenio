#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include "simulacao.h"

pthread_mutex_t *criar_mutex_partilhado(void)
{
    // O pai e os filhos precisam de aceder ao mesmo mutex.
    pthread_mutex_t *mutex = mmap(NULL, sizeof *mutex,
                                 PROT_READ | PROT_WRITE,
                                 MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (mutex == MAP_FAILED) {
        perror("Erro ao reservar memória partilhada");
        return NULL;
    }

    pthread_mutexattr_t atributos;
    int erro = pthread_mutexattr_init(&atributos);

    if (erro == 0) {
        erro = pthread_mutexattr_setpshared(&atributos, PTHREAD_PROCESS_SHARED);

        if (erro == 0) {
            erro = pthread_mutex_init(mutex, &atributos);
        }

        pthread_mutexattr_destroy(&atributos);
    }

    if (erro != 0) {
        fprintf(stderr, "Erro ao preparar o mutex: %s\n", strerror(erro));
        munmap(mutex, sizeof *mutex);
        return NULL;
    }

    return mutex;
}

int guardar_resultado(const char *nome_saida, const char *metodo,
                      const Resultado *resultado, pthread_mutex_t *mutex)
{
    int erro_mutex = pthread_mutex_lock(mutex);
    if (erro_mutex != 0) {
        fprintf(stderr, "Erro ao bloquear o mutex: %s\n", strerror(erro_mutex));
        return 1;
    }

    int erro = 0;
    FILE *saida = fopen(nome_saida, "a");

    if (saida == NULL) {
        perror(nome_saida);
        erro = 1;
    } else {
        if (fprintf(saida, "%s;%zu;%zu;%zu;%.2f\n",
                    metodo,
                    resultado->palavras_substituidas,
                    resultado->caracteres_originais,
                    resultado->caracteres_finais,
                    resultado->percentagem_poupanca) < 0) {
            perror(nome_saida);
            erro = 1;
        }

        if (fclose(saida) != 0) {
            perror(nome_saida);
            erro = 1;
        }
    }

    erro_mutex = pthread_mutex_unlock(mutex);
    if (erro_mutex != 0) {
        fprintf(stderr, "Erro ao libertar o mutex: %s\n", strerror(erro_mutex));
        return 1;
    }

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

    // Cada execução começa com um ficheiro de resultados vazio.
    FILE *saida = fopen(nome_saida, "w");
    if (saida == NULL) {
        perror(nome_saida);
        return 1;
    }
    if (fclose(saida) != 0) {
        perror(nome_saida);
        return 1;
    }

    pthread_mutex_t *mutex = criar_mutex_partilhado();
    if (mutex == NULL) {
        return 1;
    }

    int filhos_criados = 0;
    int erro = 0;

    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Erro ao criar processo");
            erro = 1;
            break;
        }

        if (pid == 0) {
            Resultado resultado;

            if (executar_dicionario(dicionarios[i], nome_texto, &resultado) != 0) {
                return 1;
            }

            return guardar_resultado(nome_saida, metodos[i], &resultado, mutex);
        }

        filhos_criados++;
    }

    while (filhos_criados > 0) {
        int estado;

        if (wait(&estado) == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("Erro ao esperar pelo processo");
            erro = 1;
            break;
        }

        filhos_criados--;

        if (!WIFEXITED(estado) || WEXITSTATUS(estado) != 0) {
            erro = 1;
        }
    }

    pthread_mutex_destroy(mutex);
    munmap(mutex, sizeof *mutex);

    if (erro) {
        fprintf(stderr, "A execução com processos terminou com erro.\n");
        return 1;
    }

    printf("As três simulações terminaram. Resultados em %s\n", nome_saida);
    return 0;
}
