/* arquivo: leitor.c
 * autores: Luiz Gustavo e Jorge Luís
 * descricao: implementa as operacoes de leitura do arquivo de dados */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include "leitor.h"
#include <ctype.h> //faz conversao de caracteres
#include "../include/trie.h"
// #include "../include/lib.h"

void normalizarCaracteres(char *palavra) {

    int j=0;
    for(int i=0; palavra[i] != '\0'; i++) {

        unsigned char c = (unsigned char)palavra[i];

        //verifica a tabela ASCII e converte para minusculo 
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) { 
            palavra[j++] = tolower(c);
        }
    }
    palavra[j] = '\0';
}

int lerDocumentos(NoTrie *raiz) {
    
    char caminho[100]; // caminho do arquivo ex: "dataset/doc001.txt"
    char palavra[200]; // guarda cada palavra lida no arquivo
    int total = 0; //de palavras unicas lidas
    
    int i;
    for(i=1; i <= 100; i++) {
        snprintf(caminho, sizeof(caminho), "dataset/doc%03d.txt", i);
        FILE *arquivo = fopen(caminho, "r");

        if(arquivo == NULL) {
            printf("Erro ao abrir o arquivo.\n");
            return 1;
        }

        //enquanto houver palavras lidas o fscanf retorna 1
        //caso ele n consiga ler mais palavras ele retorna EOF
        while (fscanf(arquivo, "%s", palavra) == 1) {
            normalizarCaracteres(palavra);  //chamamos a funcao pra normalizar as palavras
                                            //lidas no arquivos
            
            //impede de inserir palavras vazias na trie          
            if (palavra[0] != '\0') { //palavra lida
                //printf("%s\n", palavra);

                //inserirPalavra(raiz, palavra);
                total = total + inserirPalavra(raiz, palavra, i); //insere a palavra associada ao documento i            
            }
        }

        fclose(arquivo);
    }
    printf("Todos os 100 arquivos foram lidos com sucesso!\n");
    printf("Total de palavras unicas: %d\n", total);
    return 0;
}

