#include<stdio.h>
#include<stdlib.h>

typedef struct no{
   int cod;
   struct no * esq;
   struct no * dir;
}NO;

NO *raiz = NULL;
int tam = 0;


NO * buscar(int cod, NO *aux){
     if(aux == NULL){
     	return NULL;
     }else if(aux->cod == cod){
     	return aux;
     }else if(cod < aux->cod){ //esquerdo

    	 if(aux->esq != NULL){
    	    return buscar(cod, aux->esq);
    	 }else{
    	    return aux;
    	 }
     }else{ //direito

    	 if(aux->dir != NULL){
    	    return buscar(cod, aux->dir);
    	 }else{
    	    return aux;
    	 }
     }

}


NO *remover(int cod, NO *aux) {
    if (aux == NULL) { // árvore vazia
        return NULL;
    } else if (cod < aux->cod) { // vem pela esquerda
        if (aux->esq != NULL) {
            aux->esq = remover(cod, aux->esq);
        }
        return aux;
    } else if (cod > aux->cod) { // vai pela direita
        if (aux->dir != NULL) {
            aux->dir = remover(cod, aux->dir);
        }
        return aux;
    } else { // encontrou o código para remover
        if (aux->esq == NULL && aux->dir == NULL) { // nó folha
            free(aux);
            tam--;
            return NULL;
        } else if (aux->esq == NULL) { // só tem filho do lado direito
            NO *filho = aux->dir;
            free(aux);
            tam--;
            return filho;
        } else if (aux->dir == NULL) { // só tem filho do lado esquerdo
            NO *filho = aux->esq;
            free(aux);
            tam--;
            return filho;
        } else { // tem filho dos dois lados
            NO *menor_esq(NO *atual) {
                if (atual->esq == NULL) {
                    return atual;
                }
                return menor_esq(atual->esq);
            }

            NO *prox = menor_esq(aux->dir);
            aux->cod = prox->cod;
            aux->dir = remover(prox->cod, aux->dir);
            return aux;
        }
    }
}


void add (int cod){
    NO * aux = buscar(cod, raiz);

    if(aux != NULL && aux->cod == cod ){
     // codigo duplicado, nao podemos add!

    }else{

      NO *novo = malloc(sizeof(NO));
      novo->cod = cod;
      novo->esq = NULL;
      novo->dir = NULL;


     if(aux == NULL){
       raiz = novo;
       tam++;

     }else{ // aux->cod != cod - ou seja, retornou o pai do novo no!
       if(cod < aux->cod){
       	aux->esq = novo;
       	tam++;
       }else{
        aux->dir = novo;
        tam++;
       }

     }
   }
}

void pos (NO *aux){

    if(aux == NULL){
        printf("Arvore vazia!\n");
        return;
    }

    printf("Cod: %d\n", aux->cod);
    if(aux->esq != NULL){
        pos(aux->esq);
    }

    if(aux->dir != NULL){
        pos(aux->dir);
    }

}


int main() {
    // arvore sem folha
    printf("Arvore vazia (remover 10)\n");
    raiz = remover(10, raiz);
    pos(raiz);
    printf("-----------\n");

    // arvore que so tem um no
    printf("Arvore com 1 no (remover 50)\n");
    add(50);
    raiz = remover(50, raiz);
    pos(raiz);
    printf("-----------\n");

    // removendo uma folha
    printf("Remover 20 (folha)\n");
    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    raiz = remover(20, raiz);
    pos(raiz);
    printf("-----------\n");

    while (raiz != NULL) raiz = remover(raiz->cod, raiz);

    // removendo o 60
    printf("Remover 60 (um filho)\n");
    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    raiz = remover(60, raiz);
    pos(raiz);
    printf("-----------\n");


    while (raiz != NULL) raiz = remover(raiz->cod, raiz);

    // removendo uma raiz com dois filhos
    printf("Remover 50 (dois filhos e raiz)\n");
    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    raiz = remover(50, raiz);
    pos(raiz);
    printf("-----------\n");

    while (raiz != NULL) raiz = remover(raiz->cod, raiz);

    // tentando remover o valor 99 que eh inexistente
    printf("Remover 99 (ele não existe)\n");
    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    raiz = remover(99, raiz);
    pos(raiz);
    printf("-----------\n");

    return 0;
}



