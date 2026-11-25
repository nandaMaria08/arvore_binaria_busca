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


NO * remover(int cod, NO * aux){
    if(aux == NULL){ // árvore vazia
        return NULL;
    }else if(cod < aux->cod){ // vem pela esquerda
        if(aux->esq != NULL){
            aux->esq = remover(cod, aux->esq);
        }
        return aux;
    }else if(cod > aux->cod){ //vai pela direita
        if(aux->dir != NULL){
            aux->dir = remover(cod, aux->dir);
        }
        return aux;
    } else{ // encontrou o codigo pra remover
        if(aux->esq == NULL && aux->dir == NULL){ //quando remove uma folha
            free(aux);
            tam--;
            return NULL;
        }else if(aux->esq == NULL){ // só tem filho do lado direito
            NO *filho = aux->dir;
            free(aux);
            tam--;
            return filho;
        }else if(aux->dir == NULL){ // só tem filho do lado esquerdo
            NO *filho = aux->esq;
            free(aux);
            tam--;
            return filho;
        }else{ // tem filho dos dois lados
            NO *prox = buscar(cod, aux->dir);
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


int main(){

    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    pos(raiz);

    return 0;
 }




