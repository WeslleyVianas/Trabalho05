#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdbool.h>

#define TAM_ALFABETO 256

typedef struct huffman t_huffman;

t_huffman *huffman_criar(void);
void huffman_destruir(t_huffman *h);

void huffman_adicionar(t_huffman *h, unsigned char simbolo, int frequencia);
void huffman_limpar(t_huffman *h);


bool huffman_calcular(t_huffman *h);
bool huffman_calculado(const t_huffman *h);
int huffman_qtd_simbolos(const t_huffman *h);
void huffman_imprimir(const t_huffman *h);


char *huffman_codificar(const t_huffman *h, const char *texto);
char *huffman_decodificar(const t_huffman *h, const char *bits);

#endif