#include <stdio.h>
#include <stdlib.h>

void trocar(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void imprimirVetor(int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("]\n");
}

// Função de particionamento
int partition(int arr[], int low, int high, long *acoes, int nivel, int tamanhoTotal, int *vetorCompleto) {
    int pivot = arr[high]; 
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        (*acoes)++; // Comparação
        if (arr[j] < pivot) {
            i++;
            trocar(&arr[i], &arr[j]);
            (*acoes)++; // Troca
        }
    }
    trocar(&arr[i + 1], &arr[high]);
    (*acoes)++; // Troca do pivô

    // Mostra visualmente o que está acontecendo neste nível
    printf("Nivel %d (Pivot eleito: %d): ", nivel, pivot);
    imprimirVetor(vetorCompleto, tamanhoTotal);

    return (i + 1);
}

// QuickSort modificado para rastrear o Nível (Profundidade)
void quickSort(int arr[], int low, int high, long *acoes, int nivel, int *max_nivel, int tamanhoTotal, int *vetorCompleto) {
    if (low < high) {
        // Atualiza a profundidade máxima alcançada para o relatório final
        if (nivel > *max_nivel) {
            *max_nivel = nivel;
        }

        // Particiona o vetor
        int pi = partition(arr, low, high, acoes, nivel, tamanhoTotal, vetorCompleto);

        // Chamadas recursivas aumentando o nível em +1
        quickSort(arr, low, pi - 1, acoes, nivel + 1, max_nivel, tamanhoTotal, vetorCompleto);
        quickSort(arr, pi + 1, high, acoes, nivel + 1, max_nivel, tamanhoTotal, vetorCompleto);
    }
}

int main() {
    int n;
    long acoes = 0;
    int max_nivel = 0; 

    printf("--- Questão 2: QuickSort ---\n");

    printf("Digite a quantidade de numeros no vetor: ");
    scanf("%d", &n);

    int *vetor = (int *)malloc(n * sizeof(int));
    if (vetor == NULL) {
        printf("Erro na alocacao de memoria.\n");
        return 1;
    }

    printf("Digite os %d numeros inteiros:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Numero %d: ", i + 1);
        scanf("%d", &vetor[i]);
    }

    printf("\n--> Vetor Original: ");

    imprimirVetor(vetor, n);

    quickSort(vetor, 0, n - 1, &acoes, 1, &max_nivel, n, vetor);

    printf("\nRelatorio Final:\n");
    printf("1. Tamanho do vetor: %d\n", n);
    printf("2. Numero de acoes (comparacoes + trocas): %ld\n", acoes);
    printf("3. Numero de Etapas: %d\n", max_nivel);
    printf("4. Vetor ordenado: ");
    imprimirVetor(vetor, n);

    free(vetor);
    return 0;
}