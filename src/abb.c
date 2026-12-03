/* arquivo: abb.c
 * autores: Luiz Gustavo e Jorge Luís
 * descricao: implementa as operacoes da arvore binaria de busca */

#include <stdio.h>
#include <stdlib.h>
#include "../include/abb.h"

 NoABB* inserirDocumento(NoABB* raiz, int doc_id)
 {
    if (raiz == NULL) { //verifica se a raiz esta vazia
        NoABB* novoNo = (NoABB*) malloc(sizeof(NoABB));
        if (novoNo != NULL) {
            novoNo->doc_id = doc_id;
            novoNo->frequencia = 1; 
            novoNo->esq = NULL;
            novoNo->dir = NULL;
        }
        return novoNo; //retorna o endereco de memoria do novoNo
    }

    // primeiro doc_id vira a raiz
    if (doc_id == raiz->doc_id) {
        raiz->frequencia++;
    }

    // verifica se o novo no vai para direita ou esquerda
    else if (doc_id < raiz->doc_id) {
        raiz->esq = inserirDocumento(raiz->esq, doc_id);
    }
    else {
        raiz->dir = inserirDocumento(raiz->dir, doc_id);
    }

    return raiz;
 }

 NoABB* buscarDocumento(NoABB* raiz, int doc_id) {

    if (raiz == NULL || raiz->doc_id == doc_id) {
        return raiz; // Retorna o ponteiro para o nó (ou NULL se não encontrou)
    }

    // caso o ID for menor, vai para subarvore da esquerda
    if (doc_id < raiz->doc_id) {
        return buscarDocumento(raiz->esq, doc_id);
    }

    // caso maior, procura na direita
    return buscarDocumento(raiz->dir, doc_id);
}

void imprimirDocumentos(NoABB* raiz) {

    if (raiz == NULL) { // caso a raiz for nula, para a execucao
        return;
    }

    imprimirDocumentos(raiz->esq); // imprime os id do ramo da esquerda

    // pega o no atual e printa
    printf("Doc ID: %d | Frequencia: %d\n", raiz->doc_id, raiz->frequencia);

    imprimirDocumentos(raiz->dir); // imprime os id do ramo da direita
}

int alturaABB(NoABB* raiz) {
    
    // caso a arvore for vazia retorna -1, indica que nao tem altura
    if (raiz == NULL) {
        return -1;
    }

    // atribuicao de valor da altura da esquerda e da direita
    int alturaEsq = alturaABB(raiz->esq);
    int alturaDir = alturaABB(raiz->dir);

    // descobre qual lado é maior e soma 1 do nível atual
    if (alturaEsq > alturaDir) { // lembrar disso aqui ein peixe!!!!!!!!!!!!!!!!!!
        return alturaEsq + 1;
    } 
    else {
        return alturaDir + 1;
    }
}

int contarNos(NoABB* raiz) {
    
    // caso a raiz for vazia encerra
    if (raiz == NULL) {
        return 0;
    }

    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}