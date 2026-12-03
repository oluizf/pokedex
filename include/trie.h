/* arquivo: trie.h
 autores: Luiz Gustavo e Jorge Luís
 descricao: define a estrutura da arvore e os prototipos das operacoes de vocabulario e autocomplete*/

#include "abb.h"   

typedef struct NoTrie {
    struct NoTrie *filhos[26];
    int ehFimDePalavra;
    NoABB *docs;
} NoTrie; 

NoTrie* criarNoTrie();
//void inserirPalavra(NoTrie* raiz, const char* palavra);
//int inserirPalavra(NoTrie* raiz, const char* palavra);
int inserirPalavra(NoTrie* raiz, const char* palavra, int doc_id);
NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo);
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador);