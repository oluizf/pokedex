/* arquivo: trie.c
 * autores: Luiz Gustavo e Jorge Luís
 * descricao: implementa as operacoes da arvore trie */

#include <stdio.h>
#include <stdlib.h>
#include "../include/trie.h"

NoTrie* criarNoTrie() 
{
    NoTrie *novoNo; 
    novoNo = malloc(sizeof(NoTrie));

    if (novoNo != NULL) {
	  
        novoNo->ehFimDePalavra = 0;
        novoNo->docs = NULL;

	    for (int i = 0; i < 26; i++) {
	        //todos os filhos de 0 a 25 (alfabeto) comecarem em NULL
	        novoNo->filhos[i] = NULL;
	        }
    }

    return novoNo; //retorna o endereco do novo no
}

//const char* é usado pra indicar q a funcao vai somente ler e n modificar a palavra
int inserirPalavra(NoTrie* raiz, const char* palavra, int doc_id)  
{
    if (raiz == NULL) {
	return 0;
    }

    NoTrie* atual = raiz;

    // percorre a palavra ate antes do \0 
    for (int i = 0; palavra[i] != '\0'; i++) {
	    int indice = palavra[i] - 'a'; //exemplo: a = 1, mas representa filho indice[0], a - a = 0, 

	    if (atual->filhos[indice] == NULL) {
	        atual->filhos[indice] = criarNoTrie();
	    }

	    //a letra inserida representa o novo atual
	    atual = atual->filhos[indice];
    }

    atual->docs = inserirDocumento(atual->docs, doc_id);

    //atual->ehFimDePalavra = 1;

    if (atual->ehFimDePalavra == 0) {
        atual->ehFimDePalavra = 1;
        return 1;                      
    }
    return 0;                          
}

NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo) 
{
    if (raiz == NULL || prefixo == NULL) {
        return NULL;
    }

    NoTrie* atual = raiz;

    for (int i = 0; prefixo[i] != '\0'; i++) {
        
        // 'a' tem valor ASCII 97, 'b' 98, supondo que o prefixo
        // seja b, indice = 98 - 97 = 1, logo atual = atual->filhos[1]
        int indice = prefixo[i] - 'a';

        //checagem de seguranca, pra evitar segmentation fault, caso o prefixo tenha caracteres invalidos
        if (indice < 0 || indice >= 26 || atual->filhos[indice] == NULL) {
            return NULL;
        }

        atual = atual->filhos[indice];
    }

    //retorna o valor de atual, que representa o nó final do prefixo buscado, ou NULL caso não exista
    return atual; 
}

void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador) {

    //se o no for nulo ou o contador atingiu o limite de 10 ele para
    if( noPrefixo == NULL || *contador >= 10) {
        return;
    }

    if(noPrefixo->ehFimDePalavra) {
        buffer[nivel] = '\0';
        printf("%s \n", buffer); //a palavra inteira
        (*contador)++; //incremento do total de palavras imprimidas

        //para o programa se o numero de palavras imprimidas passar de 10
        if(*contador >= 10) {
            return;
        }
    }

    for(int i=0; i < 26; i++) {
        if(noPrefixo->filhos[i] != NULL) {
            buffer[nivel] = 'a' + i; //adiciona a letra no nivel atual, exemplo nivel 4 [0, 1, 2, 3, ... ] entra o i 
                                                                                     // [c, h, a, r,]
            sugerirAutocomplete(noPrefixo->filhos[i], buffer, nivel + 1, contador);
        }

        if(*contador >= 10) {
            return;
        }
    }
}
