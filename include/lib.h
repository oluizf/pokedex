/* arquivo: lib.h 
 * descricao: prototipo das funcoes*/

#include "trie.h"

void menu_inicial();
int lerDocumentos(NoTrie *raiz);
void normalizarCaracteres(char *palavra);
void executar_comandos(NoTrie *raiz);
void buscarAND(NoABB* abb1, NoABB* abb2);
