#include <stdio.h>
#include "../include/lib.h"

int main() {
    
    NoTrie *raiz = criarNoTrie();
    
    if (lerDocumentos(raiz) != 0) {
        return 1;
    }

    menu_inicial();
    return 0;
}
