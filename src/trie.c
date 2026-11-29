#include <stdio.h>
#include <stblib.h>
#include "../include/trie.h"

NoTrie* criarNoTrie() 
{
    NoTrie *novoNo = (NoTrie*) malloc(sizeof(NoTrie));

    if (novoNo != NULL) {
	novoNo->ehFimDePalavra = 0;

	for (int i = 0; i < 26; i++) {
	    //todos os filhos de 0 a 25 (alfabeto) comecarem em NULL
	    novoNo->filhos[i] = NULL;
	}
    }

    return novoNo;
}

void inserirPalavra(NoTrie* raiz, const char* palavra) 
{
    if (raiz == NULL) {
	return;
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

    atual->ehFimDePalavra = 1;

}
