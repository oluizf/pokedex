/* arquivo: abb.h
 * autores: Luiz Gustavo e Jorge Luís
 * descricao: implementa as operacoes da arvore binaria de busca */

typedef struct NoABB {
    int doc_id;
    int frequencia;
    struct NoABB *esq;
    struct NoABB *dir;
} NoABB;

NoABB* inserirDocumento(NoABB* raiz, int doc_id);
NoABB* buscarDocumento(NoABB* raiz, int doc_id);
void imprimirDocumentos(NoABB* raiz);
int alturaABB(NoABB* raiz);
int contarNos(NoABB* raiz);