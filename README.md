# Computação Paralela e Distribuída — Trabalho OpenMP

## Identificação do estudante

- **Nome:** Edson Miango Diniz
- **Número de estudante:** e212014
- **Curso:** Engenharia em Informática e Sistemas de Informação

## Descrição do trabalho

Este repositório contém a implementação e os resultados dos cinco exercícios práticos de Computação Paralela e Distribuída, utilizando C++ e OpenMP.

Os exercícios exploram a execução paralela, a distribuição do trabalho entre threads e a análise do desempenho através da variação do número de threads.

## Exercícios realizados

### Exercício 1 — Processamento de imagem de satélite
Implementação de um processamento de imagem utilizando paralelismo com `parallel for` e vetorização com `simd`.

### Exercício 2 — Auditoria de transações
Processamento paralelo de transações financeiras para calcular estatísticas, incluindo média, desvio-padrão, valor mínimo e valor máximo.

### Exercício 3 — Contagem de números primos
Implementação de duas versões para contar números primos:
- Versão com `schedule(static)`.
- Versão com `schedule(dynamic,64)`.

### Exercício 4 — Histograma de leituras IoT
Construção de um histograma paralelo a partir de leituras de sensores, utilizando histogramas privados por thread e combinação dos resultados.

### Exercício 5 — Cálculo de Pi
Aproximação do valor de Pi através de um cálculo paralelo com OpenMP, analisando o tempo de execução, o Speedup e a Eficiência.

## Resultados obtidos

A tabela apresenta o melhor tempo observado em cada exercício durante os testes realizados.

| Exercício | Configuração | Melhor tempo |
|---|---|---:|
| 1 — Satélite | 8 threads | 8.03225 ms |
| 2 — Auditoria | 6 threads | 0.47 s |
| 3 — Primos (Static) | 7 threads | 108.931 ms |
| 3 — Primos (Dynamic) | 8 threads | 63.8259 ms |
| 4 — Histograma IoT | 5 threads | 0.20 s |
| 5 — Cálculo de Pi | 8 threads | 298.96 ms |

**Nota:** Os tempos dos exercícios 2 e 4 correspondem ao tempo total de execução do programa. Nos exercícios 1, 3 e 5, os tempos foram medidos com `omp_get_wtime()` dentro do programa.

## Estrutura do repositório

```text
cpd_openmp/
├── src/       # Códigos-fonte C++
├── logs/      # Registos das execuções
├── bin/       # Executáveis compilados (não enviados ao GitHub)
├── .gitignore
└── README.md

```
## Compilação

Os programas foram compilados com o G++ e as seguintes opções:

- `-O3`: optimização do código.
- `-fopenmp`: activação do suporte a OpenMP.
- `-march=native`: optimização para a arquitectura do processador.

Comandos de compilação:

```bash
g++ -O3 -fopenmp -march=native src/lab01_satelite.cpp -o bin/lab01

g++ -O3 -fopenmp -march=native src/lab02_auditoria.cpp -o bin/lab02

g++ -O3 -fopenmp -march=native src/lab03_static.cpp -o bin/lab03_static

g++ -O3 -fopenmp -march=native src/lab03_dynamic.cpp -o bin/lab03_dynamic

g++ -O3 -fopenmp -march=native src/lab04_iot.cpp -o bin/lab04_iot

g++ -O3 -fopenmp -march=native src/lab05_pi.cpp -o bin/lab05_pi

```

## Execução e testes

O número de threads foi configurado através da variável de ambiente `OMP_NUM_THREADS`.

Exemplo de execução com quatro threads:

```bash
OMP_NUM_THREADS=4 ./bin/lab01
```

Os resultados das execuções foram registados em ficheiros `.log`, armazenados na pasta `logs/`.

## Tecnologias utilizadas

- C++
- OpenMP
- G++
- Linux
- Git
- GitHub

## Ambiente de execução

Os exercícios foram desenvolvidos e testados no seguinte ambiente:

- Sistema operativo: Ubuntu 22.04.5 LTS.
- Compilador: G++ 11.4.0.
- Versão OpenMP: 4.5.
- Arquitectura: Linux x86-64.
