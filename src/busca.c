/* arquivo: abb.c
 * autores: Luiz Gustavo e Jorge Luís
 * descricao: implementa as operacoes da arvore binaria de busca */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/abb.h"

void percorrerEVerificar(NoABB* raizMenor, NoABB* raizMaior) {
    
    // caso a palavra que raizMenor aponta for vazio, encerra
    if (raizMenor == NULL) {
        return;
    }

    // recursao para percorrer na arvore da esquerda
    percorrerEVerificar(raizMenor->esq, raizMaior);

    // encontra = variavel do tipo NoABB
    NoABB* encontrado = buscarDocumento(raizMaior, raizMenor->doc_id);
    
    if (encontrado != NULL) {
        
        // na primeira rodada, soma a frequencia dessas palavras do lado esquerda da subarvore e depois lado direito
        int somaFrequencias = raizMenor->frequencia + encontrado->frequencia;
        printf("Doc ID: %d | Frequencia Combinada: %d (Termo 1: %d, Termo 2: %d)\n", raizMenor->doc_id, somaFrequencias, raizMenor->frequencia, encontrado->frequencia);
    }
    
    // recursao para percorrer na arvore da direita
    percorrerEVerificar(raizMenor->dir, raizMaior);
}

void buscarAND(NoABB* abb1, NoABB* abb2) {
    
    if (abb1 == NULL || abb2 == NULL) {
        printf("Nenhum resultado em comum.\n");
        return;
    }

    int total1 = contarNos(abb1);
    int total2 = contarNos(abb2);

    printf("Resultado da Busca AND\n");
    
    if (total1 <= total2) {
    
        percorrerEVerificar(abb1, abb2); 
    } 
    else { 
    
        percorrerEVerificar(abb2, abb1); 
    }
}