#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_DEMO 10
#define NUM_BUCKETS_DEMO 3
#define N_BENCHMARK 10000
#define NUM_BUCKETS_BENCH 100

void mostrarvetor(int vet[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", vet[i]);
    printf("\n\n");
}

int encontrarMaximo(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int chave = arr[i];
        int j = i - 1;
        
        while (j >= 0 && arr[j] > chave) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = chave;
    }
}

void bucketSort(int arr[], int n, int num_buckets) {
    int max_val = encontrarMaximo(arr, n);
    
    int **bucket = (int**)malloc(num_buckets * sizeof(int*));
    int *bucket_count = (int*)calloc(num_buckets, sizeof(int));
    
    for (int i = 0; i < num_buckets; i++) {
        bucket[i] = (int*)malloc(n * sizeof(int));
    }
    
    for (int i = 0; i < n; i++) {
        int bucket_pos = (num_buckets * arr[i]) / (max_val + 1);
        bucket[bucket_pos][bucket_count[bucket_pos]++] = arr[i];
    }
    
    for (int i = 0; i < num_buckets; i++) {
        if (bucket_count[i] > 0) {
            insertionSort(bucket[i], bucket_count[i]);
        }
    }
    
    int pos = 0;
    for (int i = 0; i < num_buckets; i++) {
        for (int j = 0; j < bucket_count[i]; j++) {
            arr[pos++] = bucket[i][j];
        }
    }
    
    for (int i = 0; i < num_buckets; i++) {
        free(bucket[i]);
    }
    free(bucket);
    free(bucket_count);
}

void trocar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void oddEvenSort(int arr[], int n) {
    int ordenado = 0;
    
    while (!ordenado) {
        ordenado = 1;
        
        for (int i = 0; i < n-1; i += 2) {
            if (arr[i] > arr[i+1]) {
                trocar(&arr[i], &arr[i+1]);
                ordenado = 0;
            }
        }
        
        for (int i = 1; i < n-1; i += 2) {
            if (arr[i] > arr[i+1]) {
                trocar(&arr[i], &arr[i+1]);
                ordenado = 0;
            }
        }
    }
}

void copia(int destino[], int origem[], int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = origem[i];
    }
}

int verifica(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        if (arr[i] > arr[i+1]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    srand(time(NULL));
    
    printf("TESTE COM TAMANHO %d \n\n", N_DEMO);
    
    int vet_demo[N_DEMO];
    int vet_bucket_demo[N_DEMO];
    int vet_oddeven_demo[N_DEMO];
    
    for (int i = 0; i < N_DEMO; i++) {
        vet_demo[i] = rand() % 20;
    }
    
    copia(vet_bucket_demo, vet_demo, N_DEMO);
    copia(vet_oddeven_demo, vet_demo, N_DEMO);
    
    printf("Vetor original:\n");
    mostrarvetor(vet_demo, N_DEMO);
    
    printf("Bucket Sort (usando %d baldes):\n", NUM_BUCKETS_DEMO);
    bucketSort(vet_bucket_demo, N_DEMO, NUM_BUCKETS_DEMO);
    printf("Vetor ordenado:\n");
    mostrarvetor(vet_bucket_demo, N_DEMO);
    
    printf("Odd-Even Sort:\n");
    oddEvenSort(vet_oddeven_demo, N_DEMO);
    printf("Vetor ordenado:\n");
    mostrarvetor(vet_oddeven_demo, N_DEMO);

    printf("TESTE COM TAMANHO %d \n", N_BENCHMARK);
    
    int *vet_bench = (int*)malloc(N_BENCHMARK * sizeof(int));
    int *vet_bucket_bench = (int*)malloc(N_BENCHMARK * sizeof(int));
    int *vet_oddeven_bench = (int*)malloc(N_BENCHMARK * sizeof(int));
    
    for (int i = 0; i < N_BENCHMARK; i++) {
        vet_bench[i] = rand() % 100000;
    }
    
    copia(vet_bucket_bench, vet_bench, N_BENCHMARK);
    copia(vet_oddeven_bench, vet_bench, N_BENCHMARK);
    
    printf("Bucket Sort (usando %d baldes):\n", NUM_BUCKETS_BENCH);
    clock_t inicio_bucket = clock();
    bucketSort(vet_bucket_bench, N_BENCHMARK, NUM_BUCKETS_BENCH);
    clock_t fim_bucket = clock();
    double tempo_bucket = ((double) (fim_bucket - inicio_bucket)) / CLOCKS_PER_SEC;
    printf("Verificação: %s\n", verifica(vet_bucket_bench, N_BENCHMARK) ? "Ordenado corretamente" : "Erro na ordenação");
    printf("Tempo: %.6f segundos\n\n", tempo_bucket);
    
    printf("Odd-Even Sort:\n");
    clock_t inicio_oddeven = clock();
    oddEvenSort(vet_oddeven_bench, N_BENCHMARK);
    clock_t fim_oddeven = clock();
    double tempo_oddeven = ((double) (fim_oddeven - inicio_oddeven)) / CLOCKS_PER_SEC;
    printf("Verificação: %s\n", verifica(vet_oddeven_bench, N_BENCHMARK) ? "Ordenado corretamente" : "Erro na ordenação");
    printf("Tempo: %.6f segundos\n\n", tempo_oddeven);
    
    free(vet_bench);
    free(vet_bucket_bench);
    free(vet_oddeven_bench);
    
    return 0;
}