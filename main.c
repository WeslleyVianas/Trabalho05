#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "huffman.h"

#define TAM_LINHA 65536

static bool ler_linha(char *linha) {
    printf("->");
    fflush(stdout);
    if (fgets(linha, TAM_LINHA, stdin) == NULL) return false;
    linha[strcspn(linha, "\r\n")] = '\0';
    return true;
}

static char *separar_argumento(char *linha) {
    char *espaco = strchr(linha, ' ');
    if (espaco == NULL) return linha + strlen(linha);
    *espaco = '\0';
    return espaco + 1;
}

static int bits_minimos(int qtd) {
    if (qtd <= 1) return 1;
    int bits = 1;
    while ((1 << bits) < qtd) bits++;
    return bits;
}

static void comando_add(t_huffman *h, const char *argumento) {
    char simbolo;
    int frequencia;
    char resto;

    if (sscanf(argumento, "%c %d %c", &simbolo, &frequencia, &resto) != 2 ||
        frequencia < 0) {
        printf("Uso: add <caractere> <frequencia>\n");
        return;
    }
    huffman_adicionar(h, (unsigned char)simbolo, frequencia);
}

static void comando_calc(t_huffman *h) {
    if (!huffman_calcular(h)) printf("Nenhum caractere informado.\n");
}

static void comando_print(const t_huffman *h) {
    if (!huffman_calculado(h)) {
        printf("Codigos nao calculados. Use add e calc.\n");
        return;
    }
    huffman_imprimir(h);
}

static void imprimir_codificacao(const t_huffman *h, const char *texto, const char *bits) {
    double total = (double)strlen(bits);
    double com_8_bits = (double)strlen(texto) * 8.0;
    double com_minimo = (double)strlen(texto) * (double)bits_minimos(huffman_qtd_simbolos(h));
    printf("%s %.2f%% %.2f%%\n", bits, 100.0 * total / com_8_bits,
           100.0 * total / com_minimo);
}

static void comando_cod(const t_huffman *h, const char *texto) {
    if (!huffman_calculado(h)) {
        printf("Codigos nao calculados. Use add e calc.\n");
        return;
    }
    if (texto[0] == '\0') {
        printf("Uso: cod <texto>\n");
        return;
    }
    char *bits = huffman_codificar(h, texto);
    if (bits == NULL) {
        printf("O texto tem caractere sem codigo.\n");
        return;
    }
    imprimir_codificacao(h, texto, bits);
    free(bits);
}

static void comando_dec(const t_huffman *h, const char *bits) {
    if (!huffman_calculado(h)) {
        printf("Codigos nao calculados. Use add e calc.\n");
        return;
    }
    if (bits[0] == '\0') {
        printf("Uso: dec <bits>\n");
        return;
    }
    char *texto = huffman_decodificar(h, bits);
    if (texto == NULL) {
        printf("Sequencia de bits invalida.\n");
        return;
    }
    printf("%s\n", texto);
    free(texto);
}

static bool executar_comando(t_huffman *h, char *linha) {
    char *argumento = separar_argumento(linha);

    if (strcmp(linha, "add") == 0) comando_add(h, argumento);
    else if (strcmp(linha, "calc") == 0) comando_calc(h);
    else if (strcmp(linha, "print") == 0) comando_print(h);
    else if (strcmp(linha, "cod") == 0) comando_cod(h, argumento);
    else if (strcmp(linha, "dec") == 0) comando_dec(h, argumento);
    else if (strcmp(linha, "clear") == 0) huffman_limpar(h);
    else if (strcmp(linha, "exit") == 0) return false;
    else if (linha[0] != '\0') printf("Comando invalido.\n");
    return true;
}

int main(void) {
    t_huffman *h = huffman_criar();
    char linha[TAM_LINHA];

    bool continuar = true;
    while (continuar && ler_linha(linha)) {
        continuar = executar_comando(h, linha);
    }

    huffman_destruir(h);
    return 0;
}