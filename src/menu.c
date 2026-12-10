/* arquivo: menu.c*/

#include <stdio.h>
#include <string.h>
#include "../include/lib.h"

void menu_inicial() {
    
    printf("============================================================\n");
    printf("                    POKEDEX (AED II)\n");
    printf("============================================================\n");
    printf("Comandos disponiveis:\n");
    printf("  prefixo <texto>       - Exibe ate 10 sugestoes de autocomplete\n");
    printf("  buscar <palavra>      - Lista documentos e frequencia\n");
    printf("  and <p1> <p2>         - Intersecao entre duas palavras\n");
    printf("  raiox <palavra>       - Qtd de docs (N) e altura da ABB\n");
    printf("  benchmark <p1> <p2>   - Compara Trie+ABB vs Busca Linear\n");
    printf("  sair                  - Encerra o programa\n");
    printf("------------------------------------------------------------\n");
}

void executar_comandos(NoTrie *raiz) {
    char comando[100]; //exemplo "prefixo"
    char texto[100]; // exemplo "pika" 

    while (1) { 
        printf("\n> ");
        scanf("%99s", comando); 

        if (strcmp(comando, "sair") == 0) { 
            break;
        }

        if (strcmp(comando, "prefixo") == 0) { 
            
            scanf("%99s", texto); 
            normalizarCaracteres(texto); 

            NoTrie *no = buscarPrefixo(raiz, texto);
            if (texto[0] == '\0' || no == NULL) { 
                printf("Nenhuma sugestao.\n");    
                continue;   
            }

            char buffer[100];
            strcpy(buffer, texto); //buffer = texto 
            
            int contador = 0;
            sugerirAutocomplete(no, buffer, strlen(texto), &contador);
            //void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador)

        } 
        
        else if (strcmp(comando, "buscar") == 0) {
            
            scanf("%99s", texto);
            normalizarCaracteres(texto);

            NoTrie *no = buscarPrefixo(raiz, texto); 
            if (no == NULL || !no->ehFimDePalavra) {
                printf("Palavra nao encontrada.\n");
            } 
            
            else {
                if (no->docs == NULL) {
                    printf("Nenhum documento associado a esta palavra.\n");
                } 
                else {
                    imprimirDocumentos(no->docs);
                }
            }

        } 
        
        else if (strcmp(comando, "raiox") == 0) {
            
            scanf("%99s", texto);
            normalizarCaracteres(texto);

            NoTrie *no = buscarPrefixo(raiz, texto);
            
            if (no == NULL || !no->ehFimDePalavra) {
                printf("Palavra nao encontrada.\n");
            } 
            
            else {
                int totalDocs = contarNos(no->docs);
                int altura = alturaABB(no->docs);

                printf("--- Raio-X do termo [%s] ---\n", texto);
                printf("Total de documentos (N): %d\n", totalDocs);
                printf("Altura da ABB: %d\n", altura);
            }
        } 

        else if (strcmp(comando, "and") == 0) {
            char palavra1[100], palavra2[100];
            
            scanf("%99s %99s", palavra1, palavra2);
        
            normalizarCaracteres(palavra1);
            normalizarCaracteres(palavra2);
        
            NoTrie *no1 = buscarPrefixo(raiz, palavra1);
            NoTrie *no2 = buscarPrefixo(raiz, palavra2);
        
            if (no1 == NULL || !no1->ehFimDePalavra || no2 == NULL || !no2->ehFimDePalavra) {
            
                printf("Uma ou ambas as palavras nao foram encontradas.\n");
            } 
            
            else {
            
                buscarAND(no1->docs, no2->docs);
            }
        }

        else if (strcmp(comando, "benchmark") == 0) {
        
            char p1[100], p2[100];
            
            scanf("%99s %99s", p1, p2);
            
            normalizarCaracteres(p1);
            normalizarCaracteres(p2);
            benchmarkBuscaLinear(raiz, p1, p2);
        }
        
        else {
            printf("Comando desconhecido.\n");
        }
    }
}