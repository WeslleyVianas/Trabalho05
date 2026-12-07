#include "huffman.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no {
    int frequencia;
    unsigned char simbolo;
    unsigned char menor_simbolo;
    struct no *esq;
    struct no *dir;
} t_no;

struct huffman {
    int frequencia[TAM_ALFABETO];
    bool informado[TAM_ALFABETO];
    char *codigo[TAM_ALFABETO];
    t_no *raiz;
};

static void abortar_sem_memoria(void) {
    fprintf(stderr, "Erro: memoria insuficiente.\n");
    exit(EXIT_FAILURE);
}

static char *copiar_texto(const char *origem) {
    char *copia = malloc(strlen(origem) + 1);
    if (copia == NULL) abortar_sem_memoria();
    strcpy(copia, origem);
    return copia;
}

static t_no *criar_no(int frequencia, unsigned char simbolo,
                      unsigned char menor_simbolo, t_no *esq, t_no *dir) {
    t_no *no = malloc(sizeof(t_no));
    if (no == NULL) abortar_sem_memoria();
    no->frequencia = frequencia;
    no->simbolo = simbolo;
    no->menor_simbolo = menor_simbolo;
    no->esq = esq;
    no->dir = dir;
    return no;
}

static bool eh_folha(const t_no *no) {
    return no != NULL && no->esq == NULL && no->dir == NULL;
}

static void liberar_arvore(t_no *no) {
    if (no == NULL) return;
    liberar_arvore(no->esq);
    liberar_arvore(no->dir);
    free(no);
}

static bool vem_antes(const t_no *a, const t_no *b) {
    if (a->frequencia != b->frequencia) return a->frequencia < b->frequencia;
    return a->menor_simbolo < b->menor_simbolo;
}

static int criar_folhas(const t_huffman *h, t_no *lista[]) {
    int qtd = 0;
    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (h->informado[i] && h->frequencia[i] > 0) {
            lista[qtd++] = criar_no(h->frequencia[i], (unsigned char)i,
                                    (unsigned char)i, NULL, NULL);
        }
    }
    return qtd;
}

static t_no *extrair_menor(t_no *lista[], int *qtd) {
    int menor = 0;
    for (int i = 1; i < *qtd; i++) {
        if (vem_antes(lista[i], lista[menor])) menor = i;
    }
    t_no *escolhido = lista[menor];
    lista[menor] = lista[*qtd - 1];
    (*qtd)--;
    return escolhido;
}

static t_no *unir_nos(t_no *esq, t_no *dir) {
    unsigned char menor = esq->menor_simbolo < dir->menor_simbolo
                              ? esq->menor_simbolo : dir->menor_simbolo;
    return criar_no(esq->frequencia + dir->frequencia, 0, menor, esq, dir);
}

static t_no *construir_arvore(const t_huffman *h) {
    t_no *lista[TAM_ALFABETO];
    int qtd = criar_folhas(h, lista);
    if (qtd == 0) return NULL;

    while (qtd > 1) {
        t_no *esq = extrair_menor(lista, &qtd);
        t_no *dir = extrair_menor(lista, &qtd);
        lista[qtd++] = unir_nos(esq, dir);
    }
    return lista[0];
}

static void gerar_codigos(t_huffman *h, const t_no *no, char *caminho, int profundidade) {
    if (eh_folha(no)) {
        caminho[profundidade] = '\0';
        h->codigo[no->simbolo] = copiar_texto(profundidade > 0 ? caminho : "0");
        return;
    }
    caminho[profundidade] = '0';
    gerar_codigos(h, no->esq, caminho, profundidade + 1);
    caminho[profundidade] = '1';
    gerar_codigos(h, no->dir, caminho, profundidade + 1);
}

static void descartar_calculo(t_huffman *h) {
    liberar_arvore(h->raiz);
    h->raiz = NULL;
    for (int i = 0; i < TAM_ALFABETO; i++) {
        free(h->codigo[i]);
        h->codigo[i] = NULL;
    }
}

t_huffman *huffman_criar(void) {
    t_huffman *h = calloc(1, sizeof(t_huffman));
    if (h == NULL) abortar_sem_memoria();
    return h;
}

void huffman_destruir(t_huffman *h) {
    if (h == NULL) return;
    descartar_calculo(h);
    free(h);
}

void huffman_adicionar(t_huffman *h, unsigned char simbolo, int frequencia) {
    if (h == NULL || frequencia < 0) return;
    h->frequencia[simbolo] = frequencia;
    h->informado[simbolo] = (frequencia > 0);
    descartar_calculo(h);
}

void huffman_limpar(t_huffman *h) {
    if (h == NULL) return;
    memset(h->frequencia, 0, sizeof(h->frequencia));
    memset(h->informado, 0, sizeof(h->informado));
    descartar_calculo(h);
}

bool huffman_calcular(t_huffman *h) {
    if (h == NULL) return false;
    descartar_calculo(h);
    h->raiz = construir_arvore(h);
    if (h->raiz == NULL) return false;

    char caminho[TAM_ALFABETO + 1];
    gerar_codigos(h, h->raiz, caminho, 0);
    return true;
}

bool huffman_calculado(const t_huffman *h) {
    return h != NULL && h->raiz != NULL;
}

int huffman_qtd_simbolos(const t_huffman *h) {
    if (h == NULL) return 0;
    int qtd = 0;
    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (h->codigo[i] != NULL) qtd++;
    }
    return qtd;
}

void huffman_imprimir(const t_huffman *h) {
    if (h == NULL) return;
    for (int i = 0; i < TAM_ALFABETO; i++) {
        if (h->codigo[i] != NULL)
            printf("%c com frequencia %d codificado como %s\n",
                   i, h->frequencia[i], h->codigo[i]);
    }
}

static long tamanho_codificado(const t_huffman *h, const char *texto) {
    long total = 0;
    for (const char *p = texto; *p != '\0'; p++) {
        const char *codigo = h->codigo[(unsigned char)*p];
        if (codigo == NULL) return -1;
        total += (long)strlen(codigo);
    }
    return total;
}

char *huffman_codificar(const t_huffman *h, const char *texto) {
    if (h == NULL || texto == NULL || texto[0] == '\0' || !huffman_calculado(h)) {
        return NULL;
    }

    long tamanho = tamanho_codificado(h, texto);
    if (tamanho < 0) return NULL;

    char *saida = malloc((size_t)tamanho + 1);
    if (saida == NULL) abortar_sem_memoria();

    char *destino = saida;
    for (const char *p = texto; *p != '\0'; p++) {
        const char *codigo = h->codigo[(unsigned char)*p];
        size_t tam = strlen(codigo);
        memcpy(destino, codigo, tam);
        destino += tam;
    }
    *destino = '\0';
    return saida;
}

static const t_no *descer(const t_no *no, char bit) {
    if (no == NULL || (bit != '0' && bit != '1')) return NULL;
    return bit == '0' ? no->esq : no->dir;
}

char *huffman_decodificar(const t_huffman *h, const char *bits) {
    if (h == NULL || bits == NULL || bits[0] == '\0' || !huffman_calculado(h)) {
        return NULL;
    }

    size_t len_bits = strlen(bits);
    char *saida = malloc(len_bits + 1);
    if (saida == NULL) abortar_sem_memoria();

    size_t tam = 0;
    const t_no *atual = h->raiz;


    if (eh_folha(h->raiz)) {
        for (size_t i = 0; i < len_bits; i++) {
            if (bits[i] != '0') {
                free(saida);
                return NULL;
            }
            saida[tam++] = (char)h->raiz->simbolo;
        }
        saida[tam] = '\0';
        return saida;
    }

    for (const char *p = bits; *p != '\0'; p++) {
        atual = descer(atual, *p);
        if (atual == NULL) {
            free(saida);
            return NULL;
        }
        if (eh_folha(atual)) {
            saida[tam++] = (char)atual->simbolo;
            atual = h->raiz;
        }
    }

    if (atual != h->raiz) {
        free(saida);
        return NULL;
    }

    saida[tam] = '\0';
    return saida;
}