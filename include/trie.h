/* arquivo: trie.h
 autores: Luiz Gustavo e Jorge Luís
 descricao: define a estrutura da arvore e os prototipos das operacoes de vocabulario e autocomplete*/
    
typedef struct NoABB {
    int idDocumento;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

typedef struct NoTrie {
    struct NoTrie *filhos[26];
    int ehFimDePalavra;
    // Na Semana 2, você adicionará aqui o ponteiro para a raiz da ABB:
    // struct NoABB *docs;
} NoTrie; 

NoTrie* criarNoTrie();
//void inserirPalavra(NoTrie* raiz, const char* palavra);
int inserirPalavra(NoTrie* raiz, const char* palavra);
NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo);
void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador);