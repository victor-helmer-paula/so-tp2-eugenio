## Ambiente das medições

As medições foram realizadas numa máquina virtual Ubuntu no VirtualBox.

| Componente | Configuração |
|---|---|
| Sistema operativo | Ubuntu 26.04.1 LTS |
| Compilador | GCC 15.2.0 |
| Processador apresentado à VM | Intel Core i5-6200U @ 2.30 GHz |
| Processadores virtuais | 2 |
| Memória total visível no Ubuntu | 2,6 GiB |
| Opções de compilação | `-Wall -Wextra -std=c11`, com `-pthread` nas versões com processos e threads |

Foram realizadas 10 rondas. Em cada ronda correram, por esta ordem, as versões
com scripts, C sequencial, processos e threads. Cada medição incluiu as três
simulações e a escrita dos resultados. A compilação e a preparação dos dados
foram feitas antes das medições.

Os 40 tempos estão em `resultados/tempos.csv`. Para recalcular a média, o
mínimo e o máximo de cada versão, executar na raiz do projeto:

`bash scripts/resumir_tempos.sh`

O resumo é guardado em `resultados/resumo_tempos.csv`.


## Compilação e execução

Executar os comandos na raiz do repositório, em Linux.

### Compilar as três versões em C

```bash
gcc -Wall -Wextra -std=c11 src/sequencial.c src/simulacao.c -o sequencial
gcc -Wall -Wextra -std=c11 -pthread src/processos.c src/simulacao.c -o processos
gcc -Wall -Wextra -std=c11 -pthread src/threads.c src/simulacao.c -o threads
```

### Reproduzir as medições

```bash
bash scripts/medir_tempos.sh
bash scripts/resumir_tempos.sh
cat resultados/resumo_tempos.csv
```

O primeiro script executa dez rondas com o texto `dados/teste.txt` e os três
dicionários da pasta `dicionarios/`. Cada ronda mede o tempo total das três
simulações em cada versão. Uma nova execução substitui os ficheiros locais
das medições anteriores.

Para consultar o resumo ou voltar a calculá-lo a partir dos 40 tempos já
guardados, basta executar o segundo script.
