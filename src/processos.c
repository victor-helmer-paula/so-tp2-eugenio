#include <stdio.h>
#include <locale.h>
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>
#include "simulacao.h"

int main(int argc, char *argv[])
{
    if (argc != 5) {
        fprintf(stderr,
                "Uso: %s texto.txt contracao.txt truncagem.txt metodo3.txt\n",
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

            printf("%s;%zu;%zu;%zu;%.2f\n",
                   metodos[i],
                   resultado.palavras_substituidas,
                   resultado.caracteres_originais,
                   resultado.caracteres_finais,
                   resultado.percentagem_poupanca);

            return 0;
        }

        filhos_criados++;
    }

    // O pai espera por todos os filhos que conseguiu criar.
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

    if (erro) {
        fprintf(stderr, "A execução com processos terminou com erro.\n");
        return 1;
    }

    printf("As três simulações terminaram.\n");
    return 0;
}
