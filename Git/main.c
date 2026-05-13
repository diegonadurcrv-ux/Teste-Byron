#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ord.h"

// Função auxiliar para imprimir vetores
void imprime_vetor(int *vet, int tam) {
    printf("[");
    for (int i = 0; i < tam; i++) {
        printf("%d%s", vet[i], (i < tam - 1) ? ", " : "");
    }
    printf("]\n");
}

// Função auxiliar para copiar vetores (para testar algoritmos no mesmo cenário)
void copia_vetor(int *origem, int *destino, int tam) {
    for(int i = 0; i < tam; i++) {
        destino[i] = origem[i];
    }
}

int main() {
    int vet_original[] = {2, 7, 1, -1, 3, 5};

    int tam = sizeof(vet_original) / sizeof(vet_original[0]); 

    int *vet_teste = cria_vetor(tam); 
    met *metricas_atuais;

    printf("=== VETOR ORIGINAL ===\n");
    imprime_vetor(vet_original, tam);
    printf("--------------------------------------------------\n\n");

    // --- TESTE: BOLHA ---
    copia_vetor(vet_original, vet_teste, tam);
    metricas_atuais = bolha(vet_teste, tam);
    printf(">> BUBBLE SORT\n");
    imprime_vetor(vet_teste, tam);
    // Como a struct metricas está definida apenas no .c, 
    // precisamos ler os valores castando o ponteiro adequadamente 
    // (Padrão: int[0] é comp, int[1] é mov baseado na struct)
    int *dados_met = (int*)metricas_atuais;
    printf("Comparacoes: %d | Movimentacoes: %d\n\n", dados_met[0], dados_met[1]);
    free(metricas_atuais);

    // --- TESTE: BOLHA INTELIGENTE ---
    copia_vetor(vet_original, vet_teste, tam);
    metricas_atuais = bolhaInteligente(vet_teste, tam);
    printf(">> BUBBLE SORT INTELIGENTE\n");
    imprime_vetor(vet_teste, tam);
    dados_met = (int*)metricas_atuais;
    printf("Comparacoes: %d | Movimentacoes: %d\n\n", dados_met[0], dados_met[1]);
    free(metricas_atuais);

    // --- TESTE: SELEÇÃO ---
    copia_vetor(vet_original, vet_teste, tam);
    metricas_atuais = selecao(vet_teste, tam);
    printf(">> SELECTION SORT\n");
    imprime_vetor(vet_teste, tam);
    dados_met = (int*)metricas_atuais;
    printf("Comparacoes: %d | Movimentacoes: %d\n\n", dados_met[0], dados_met[1]);
    free(metricas_atuais);

    // --- TESTE: INSERÇÃO ---
    copia_vetor(vet_original, vet_teste, tam);
    metricas_atuais = insercao(vet_teste, tam);
    printf(">> INSERTION SORT\n");
    imprime_vetor(vet_teste, tam);
    dados_met = (int*)metricas_atuais;
    printf("Comparacoes: %d | Movimentacoes: %d\n\n", dados_met[0], dados_met[1]);
    free(metricas_atuais);

    // --- TESTE: MERGE SORT ---
    copia_vetor(vet_original, vet_teste, tam);
    mergeSort(vet_teste, 0, tam - 1);
    printf(">> MERGE SORT\n");
    imprime_vetor(vet_teste, tam);
    printf("\n");
    
    // --- TESTE: QUICK SORT ---
    copia_vetor(vet_original, vet_teste, tam);
    quickSort(vet_teste, 0, tam - 1);
    printf(">> QUICK SORT\n");
    imprime_vetor(vet_teste, tam);

    // Liberando memória alocada
    free(vet_teste);

    return 0;
}