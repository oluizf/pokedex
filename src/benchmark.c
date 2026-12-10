#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "../include/trie.h"

void benchmarkBuscaLinear(NoTrie* raiz, const char* palavra1, const char* palavra2) {
    printf("\n========================================\n");
    printf("         RELATORIO DE BENCHMARK         \n");
    printf("========================================\n");
    printf("Consulta AND: '%s' E '%s'\n\n", palavra1, palavra2);

    clock_t inicioLinear = clock(); //comeca a contar o tempo da busca linear
    
    int encontradosLinear = 0;
    char caminho[100];
    char conteudo[50000]; //guarda o arquivo inteiro de uma vez

    for (int i = 1; i <= 100; i++) {
        snprintf(caminho, sizeof(caminho), "dataset/doc%03d.txt", i);
        
        FILE *arq = fopen(caminho, "r");
        if (arq != NULL) {
            //le o arquivo todo, o -1 deixa espaco pro \0
            size_t bytesLidos = fread(conteudo, 1, sizeof(conteudo) - 1, arq);
            conteudo[bytesLidos] = '\0'; //fecha o texto como string
            fclose(arq);

            for (int k = 0; conteudo[k] != '\0'; k++) {
                conteudo[k] = tolower(conteudo[k]);
            }

            //strstr procura a palavra dentro do texto, as duas tem que estar no doc (AND)
            if (strstr(conteudo, palavra1) != NULL && strstr(conteudo, palavra2) != NULL) {
                encontradosLinear++;
            }
        }
    }

    clock_t fimLinear = clock();
    double tempoLinear = ((double)(fimLinear - inicioLinear)) / CLOCKS_PER_SEC; //converte pra segundos, o double evita divisao inteira

    clock_t inicioIndexado = clock();

    NoTrie *no1 = buscarPrefixo(raiz, palavra1);
    NoTrie *no2 = buscarPrefixo(raiz, palavra2);
    
    int encontradosIndexado = 0;
    if (no1 != NULL && no1->ehFimDePalavra && no2 != NULL && no2->ehFimDePalavra) {
        int t1 = contarNos(no1->docs);
        int t2 = contarNos(no2->docs);
        encontradosIndexado = (t1 <= t2) ? t1 : t2; //pega o menor dos dois, tipo um if/else
    }

    clock_t fimIndexado = clock();
    double tempoIndexado = ((double)(fimIndexado - inicioIndexado)) / CLOCKS_PER_SEC;

    printf("[Busca Linear (Bruta)]\n");
    printf(" - Tempo gasto: %.6f segundos\n", tempoLinear);
    printf(" - Documentos encontrados: %d\n\n", encontradosLinear);

    printf("[Busca Indexada (Trie + ABB)]\n");
    printf(" - Tempo gasto: %.6f segundos\n", tempoIndexado);
    printf(" - Documentos processados no indice: %d\n", encontradosIndexado);
    printf(" - Otimizacao: A indexacao acessa os dados em O(L + log N)!\n");
    printf("========================================\n");
}