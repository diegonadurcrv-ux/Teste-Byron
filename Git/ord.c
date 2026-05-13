#include <stdio.h>
#include <stdlib.h>
#include "ord.h"

struct metricas {
    int comp, mov;
};

met *alocaMetricas() {
    met *metricas = malloc(sizeof(met));
    metricas->comp = 0;
    metricas->mov = 0;
    return metricas;
}

int *cria_vetor(int tam) {
    int *vet = malloc(sizeof(int) * tam);
    return vet;
}

met *bolha(int *vet, int tam) {
    int aux;  
    met *m = alocaMetricas();
  
    for (int i = 0; i < tam; i++) {
        for (int j = 1; j < tam; j++) {
            m->comp++;
            if (vet[j] < vet[j-1]) {
                aux = vet[j];
                vet[j] = vet[j-1];
                vet[j-1] = aux;
                m->mov++;
            }
        }
    }
    return m;
}

met *bolhaInteligente(int *vet, int tam) { 
    int aux, ordenado;
    met *m = alocaMetricas();

    for (int i = 0; i < tam; i++) {
        ordenado = 1;
        for(int j = 1; j < tam-i; j++) {
            m->comp++;
            if (vet[j] < vet[j-1]) {
                aux = vet[j];
                vet[j] = vet[j-1];
                vet[j-1] = aux;
                m->mov++;
                ordenado = 0;
            }  
        }
         if (ordenado)
                break;
    }
    return m;
}

met *selecao(int *vet, int tam) {
    int aux;
    met *m = alocaMetricas();

    for (int i = 0; i < tam; i++) {
        int menor = i;
        for (int j = i+1; j < tam; j++) {
            m->comp++;
            if (vet[j] < vet[menor]) 
                menor = j;
        }
        if (menor != i) { // CASO NÃO TENHA MÉTRICAS, NÃO PRECISA DESTA CONDIÇÃO
            aux = vet[menor];
            vet[menor] = vet[i];
            vet[i] = aux;
            m->mov++;
        }
    }
    return m;
}
met *insercao(int *vet, int tam) {
    int aux, pos;
    met *m = alocaMetricas();

    for (int i = 1; i < tam; i++) {
        aux = vet[i];
        m->mov++;
        pos = i-1;
        while(pos >= 0) {
            m->comp++;
            if (aux < vet[pos]) {
                vet[pos+1] = vet[pos];
                pos--;
                m->mov++;
            }
            else break;
        }
        vet[pos+1] = aux;
        m->mov++;
    }
    return m;
}

void mergeSort(int *vet, int ini, int fim) {
    int meio = (fim+ini)/2;

    if (ini < fim) {
        mergeSort(vet, ini, meio);
        mergeSort(vet, meio+1, fim);
        merge(vet, ini, meio, fim);
    }
}

void merge(int *vet, int ini, int meio, int fim) {
    int tam1 = meio-ini+1, tam2 = fim-meio, tam3 = fim-ini+1;
    int *v1 = malloc(sizeof(int) * tam1), *v2 = malloc(sizeof(int) * tam2), *aux = malloc(sizeof(int) * tam3);

    for (int i = 0; i < tam1; i++) {
        v1[i] = vet[ini + i];
    }

    for (int i = 0; i < tam2; i++) {
        v2[i] = vet[meio + 1 + i];
    }
    
    int i = 0,j = 0, k = 0;
    while(i < tam1 && j < tam2) {
        if (v1[i] < v2[j]) aux[k++] = v1[i++];
        else aux[k++] = v2[j++]; 
    }

    while(i < tam1) aux[k++] = v1[i++];
    while(j < tam2) aux[k++] = v2[j++];

    for(int i = 0; i < tam3; i++) 
        vet[ini + i] = aux[i];
    
    free(v1); free(v2); free(aux);
}

void quickSort(int *vet, int ini, int fim) {
    if (ini < fim) {
        int pivo = particiona(vet, ini, fim);
        quickSort(vet, ini, pivo-1);
        quickSort(vet, pivo+1, fim);
    }
}

int particiona(int *vet, int ini, int fim) {
    // implementando mediana de 3
    int meio = (ini + fim) / 2;

    int aux;
    if (vet[ini] > vet[meio]) {
        aux = vet[ini]; vet[ini] = vet[meio]; vet[meio] = aux;
    }
    if (vet[ini] > vet[fim]) {
        aux = vet[ini]; vet[ini] = vet[fim]; vet[fim] = aux;
    }
    if (vet[meio] > vet[fim]) {
        aux = vet[meio]; vet[meio] = vet[fim]; vet[fim] = aux;
    }

    aux = vet[meio];
    vet[meio] = vet[ini];
    vet[ini] = aux;

    // Daqui para baixo, a lógica de partição continua a mesma 
    int pivo = vet[ini], pos = ini, aux1, aux2;

    for (int i = ini + 1; i <= fim; i++) {
        if (vet[i] < pivo) {
            pos++;
            if (i != pos) {
                aux1 = vet[i];
                vet[i] = vet[pos];
                vet[pos] = aux1;
            }
        }
    }
    aux2 = vet[pos];
    vet[pos] = vet[ini];
    vet[ini] = aux2;
    
    return pos;
}

