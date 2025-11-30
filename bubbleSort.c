#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h> 

// Função auxiliar para trocar dois elementos
void trocar(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

// Função para imprimir o vetor (usada para exibir as etapas)
void imprimirVetor(int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("]\n");
}

// Implementação do BubbleSort
void bubbleSort(int arr[], int n, long *acoes, int *etapas) {
    int i, j;
    bool trocou; // Flag para otimização (para parar quando estiver ordenado)

    for (i = 0; i < n - 1; i++) {
        trocou = false;
        
        // Início de uma nova etapa (passada completa pelo vetor)
        (*etapas)++; 
        
        for (j = 0; j < n - i - 1; j++) {
            (*acoes)++; // Contabiliza comparação
            
            if (arr[j] > arr[j + 1]) {
                trocar(&arr[j], &arr[j + 1]);
                (*acoes)++; // Contabiliza troca
                trocou = true;
            }
        }

        // Exibe o estado do vetor ao final desta etapa
        printf("Etapa %d: ", *etapas);
        imprimirVetor(arr, n);

        // Se não houve nenhuma troca nesta passada, o vetor já está ordenado
        if (trocou == false)
            break;
    }
}

int main() {
    int n;
    long acoes = 0;
    int etapas = 0;

    printf("--- Questao 1: BubbleSort ---\n");
    
    printf("Digite a quantidade de numeros no vetor: ");
    scanf("%d", &n);

    int *vetor = (int *)malloc(n * sizeof(int));
    if (vetor == NULL) {
        printf("Erro na alocaçao de memoria.\n");
        return 1;
    }

    printf("Digite os %d numeros inteiros:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Numero %d: ", i + 1);
        scanf("%d", &vetor[i]);
    }

    printf("\n--> Vetor Original: ");
    imprimirVetor(vetor, n);
    printf("\n--- Executando Etapas ---\n");

    bubbleSort(vetor, n, &acoes, &etapas);

    printf("\nRelatorio Final:\n");
    printf("1. Tamanho do vetor: %d\n", n);
    printf("2. Numero de acoes (comparacoes + trocas): %ld\n", acoes);
    printf("3. Numero de Etapas (Passadas): %d\n", etapas);
    printf("4. Vetor ordenado: ");
    imprimirVetor(vetor, n);

    free(vetor);
    return 0;
}