#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. O Mapa de Conversão (Tabela Reversa)
// Transforma o caractere ASCII (A-Z, a-z, 0-9, +, /) no seu valor de 6 bits (0 a 63)
int valor_base64(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';           // 'A' é 0, 'B' é 1...
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;      // 'a' é 26, 'b' é 27...
    if (c >= '0' && c <= '9') return c - '0' + 52;      // '0' é 52, '1' é 53...
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1; // Retorna -1 para o preenchimento '=' ou caracteres inválidos
}

// 2. A Função Principal
// Lê a string base64 e grava os bytes reais no array 'saida'
int decodificar_base64(const char *entrada, unsigned char *saida) {
    int tamanho_entrada = strlen(entrada);
    int tamanho_saida = 0;

    // O Base64 sempre trabalha em blocos de 4 caracteres.
    // Se não for múltiplo de 4, a string está corrompida.
    if (tamanho_entrada % 4 != 0) return -1; 

    // 3. A Dança dos Bits: Lendo de 4 em 4
    for (int i = 0; i < tamanho_entrada; i += 4) {
        // Pegamos os 4 caracteres e já convertemos para os valores de 0 a 63
        int v1 = valor_base64(entrada[i]);
        int v2 = valor_base64(entrada[i+1]);
        int v3 = valor_base64(entrada[i+2]);
        int v4 = valor_base64(entrada[i+3]);

        // Byte 1: Pega os 6 bits de v1 e empurra 2 casas pra esquerda.
        // Depois, pega os 2 bits mais altos de v2 (empurrando 4 casas pra direita) e junta.
        saida[tamanho_saida++] = (v1 << 2) | ((v2 >> 4) & 0x03);

        // Byte 2: Verifica o Padding '='. Se for uma letra normal, continua.
        if (entrada[i+2] != '=') {
            // Pega os 4 bits que sobraram de v2 e empurra 4 casas pra esquerda.
            // Junta com os 4 bits mais altos de v3.
            saida[tamanho_saida++] = ((v2 & 0x0F) << 4) | ((v3 >> 2) & 0x0F);
        }

        // Byte 3: Verifica o último Padding '='.
        if (entrada[i+3] != '=') {
            // Pega os 2 bits que sobraram de v3 e empurra 6 casas pra esquerda.
            // Junta com todos os 6 bits de v4.
            saida[tamanho_saida++] = ((v3 & 0x03) << 6) | (v4 & 0x3F);
        }
    }

    return tamanho_saida; // Retorna quantos bytes foram gerados
}

// Testando o decodificador
int main() {
    // "TWFu" em Base64 significa "Man"
    // "SGVsbG8gV29ybGQ=" significa "Hello World"
    const char *texto_codificado = "SGVsbG8gV29ybGQ="; 
    
    // O tamanho da saída nunca será maior que o tamanho da entrada
    unsigned char buffer_saida[256] = {0}; 

    int bytes_decodificados = decodificar_base64(texto_codificado, buffer_saida);

    if (bytes_decodificados >= 0) {
        printf("Sucesso!\n");
        printf("Texto original: %s\n", buffer_saida);
        printf("Tamanho: %d bytes\n", bytes_decodificados);
    } else {
        printf("Erro: A string fornecida não é um Base64 valido.\n");
    }

    return 0;
}