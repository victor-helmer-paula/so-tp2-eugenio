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
