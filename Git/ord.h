typedef struct metricas met;

met *alocaMetricas();
int *cria_vetor(int tam);
met *bolha(int *vet, int tam);
met *bolhaInteligente(int *vet, int tam);
met *selecao(int *vet, int tam);
met *insercao(int *vet, int tam);
void mergeSort(int *vet, int ini, int fim);
void merge(int *vet, int ini, int meio, int fim);
void quickSort(int *vet, int ini, int fim);
int particiona(int *vet, int ini, int fim);