#include <stdio.h>
#include "../include/lib.h"

int main() {
    
    NoTrie *raiz = criarNoTrie(); //cria a raiz da trie 
                                  //um no vazio que nao representa nada
                                  
    if (lerDocumentos(raiz) != 0) { //se ler documentos retornar diferente de 0 ele encerra
        return 1;
    }

    menu_inicial();
    executar_comandos(raiz);
    return 0;
}
