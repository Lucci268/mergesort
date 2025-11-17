#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL 100000
#define PART 1000
#define PAUSE 25

void quicksort(int *v, int ini, int fim){
    if(ini >= fim) return;

    int p = v[(ini + fim) / 2];
    int tam = fim - ini + 1;

    int *menor = malloc(tam * sizeof(int));
    int *maior = malloc(tam * sizeof(int));

    int i, m = 0, M = 0;

    for(i = ini; i <= fim; i++){
        if(v[i] < p) menor[m++] = v[i];
        else if(v[i] > p) maior[M++] = v[i];
    }

    int iguais = tam - m - M;

    int pos = ini;
    for(i = 0; i < m; i++) v[pos++] = menor[i];
    for(i = 0; i < iguais; i++) v[pos++] = p;
    for(i = 0; i < M; i++) v[pos++] = maior[i];

    free(menor);
    free(maior);

    quicksort(v, ini, ini + m - 1);
    quicksort(v, fim - M + 1, fim);
}

void copiaParticoesOrdenadas(const char *orig, const char *temp){
    FILE *f = fopen(orig,"rb");
    FILE *g = fopen(temp,"wb");
    int *v = malloc(PART*sizeof(int));
    int lidos;
    while((lidos=fread(v,sizeof(int),PART,f))>0){
        quicksort(v,0,lidos-1);
        fwrite(v,sizeof(int),lidos,g);
    }
    free(v);
    fclose(f);
    fclose(g);
}

void intercalaPassagem(const char *arqA, const char *arqB, int tamPart){
    FILE *a=fopen(arqA,"rb");
    FILE *b=fopen(arqB,"wb");
    int *v1=malloc(tamPart*sizeof(int));
    int *v2=malloc(tamPart*sizeof(int));
    int l1,l2,i,j;

    while(1){
        l1=fread(v1,sizeof(int),tamPart,a);
        if(l1==0) break;
        l2=fread(v2,sizeof(int),tamPart,a);

        i=j=0;
        while(i<l1 || j<l2){
            if(i<l1 && (j==l2 || v1[i]<=v2[j])) fwrite(&v1[i++],sizeof(int),1,b);
            else fwrite(&v2[j++],sizeof(int),1,b);
        }
    }

    free(v1);
    free(v2);
    fclose(a);
    fclose(b);
}

void exibirArquivo(const char *nome){
    FILE *f=fopen(nome,"rb");
    int x,cont=0;
    while(fread(&x,sizeof(int),1,f)){
        printf("%d ",x);
        cont++;
        if(cont==PAUSE){
            cont=0;
            printf("\nAperte ENTER para continuar...");
            getchar();
        }
    }
    fclose(f);
}

int main(){
    srand(time(NULL));

    FILE *f = fopen("original.bin","wb");
    for(int i=0;i<TOTAL;i++){
        int n = 1 + rand()%1000000;
        fwrite(&n,sizeof(int),1,f);
    }
    fclose(f);

    copiaParticoesOrdenadas("original.bin","temp.bin");

    int tam = PART;
    int toggle = 0;

    while(tam < TOTAL){
        if(toggle==0) intercalaPassagem("temp.bin","original.bin",tam);
        else intercalaPassagem("original.bin","temp.bin",tam);

        tam *= 2;
        toggle = 1 - toggle;
    }

    if(toggle==0) exibirArquivo("original.bin");
    else exibirArquivo("temp.bin");

    return 0;
}
