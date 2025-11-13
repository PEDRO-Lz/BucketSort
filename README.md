# Algoritmos de Ordenação em C

Este código é uma implementação de dois algoritmos de ordenação: **Bucket Sort** e **Odd-Even Sort** (também conhecido como Brick Sort). O programa também realiza testes e marca tempo de execução para comparar o desempenho desses algoritmos para diferentes tamanhos de vetores.

- **Bucket Sort**
  - Utiliza buckets para agrupar elementos, ordenando cada bucket com o método Insertion Sort.

- **Odd-Even Sort**
  - Algoritmo de ordenação simples baseado em comparações pares e ímpares.


## O programa gera dois conjuntos de testes:
- **Demo:** Vetor pequeno (`N_DEMO`)
- **Benchmark:** Vetor grande (`N_BENCHMARK`)

Para cada conjunto, o vetor é ordenado utilizando os dois algoritmos, e o tempo de execução é exibido. Também é feita uma verificação para garantir que o vetor ficou ordenado corretamente.


## Observações

- Odd-Even Sort é significativamente mais lento para grandes vetores.
- Bucket Sort pode ser ajustado alterando o número de buckets usados. Para melhores resultados, escolha o número de buckets próximo à raiz quadrada do tamanho do vetor (por exemplo, para 10.000 elementos, use cerca de 100 buckets).  


![saída](print.png)