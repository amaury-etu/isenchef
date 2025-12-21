#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/cipher.h"

// XOR CIPHER

Buffer* xor_cipher(const uint8_t *data, size_t size, const char *key) {
    if (!key || strlen(key) == 0) {
        fprintf(stderr, "Error: XOR key is empty\n");
        return NULL;
    }
    
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(size);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = size;
    
    size_t key_len = strlen(key);
    for (size_t i = 0; i < size; i++) {
        buffer->data[i] = data[i] ^ key[i % key_len];
    }
    
    return buffer;
}

// CAESAR CIPHER

Buffer* caesar_cipher(const uint8_t *data, size_t size, int shift) {
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(size);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = size;
    
    // Normaliser le décalage
    shift = shift % 26;
    if (shift < 0) shift += 26;
    
    for (size_t i = 0; i < size; i++) {
        uint8_t c = data[i];
        
        if (c >= 'A' && c <= 'Z') {
            buffer->data[i] = ((c - 'A' + shift) % 26) + 'A';
        } else if (c >= 'a' && c <= 'z') {
            buffer->data[i] = ((c - 'a' + shift) % 26) + 'a';
        } else {
            buffer->data[i] = c;
        }
    }
    
    return buffer;
}

// RC4 CIPHER

// Structure pour l'état RC4
typedef struct {
    uint8_t S[256];
    uint8_t i;
    uint8_t j;
} RC4_State;

static void rc4_init(RC4_State *state, const char *key) {
    size_t key_len = strlen(key);
    
    // Initialisation de S
    for (int i = 0; i < 256; i++) {
        state->S[i] = i;
    }
    
    // Key-scheduling algorithm (KSA)
    uint8_t j = 0;
    for (int i = 0; i < 256; i++) {
        j = (j + state->S[i] + (uint8_t)key[i % key_len]) % 256;
        
        // Swap S[i] et S[j]
        uint8_t temp = state->S[i];
        state->S[i] = state->S[j];
        state->S[j] = temp;
    }
    
    state->i = 0;
    state->j = 0;
}

static uint8_t rc4_output(RC4_State *state) {
    // Pseudo-random generation algorithm (PRGA)
    state->i = (state->i + 1) % 256;
    state->j = (state->j + state->S[state->i]) % 256;
    
    // Swap S[i] et S[j]
    uint8_t temp = state->S[state->i];
    state->S[state->i] = state->S[state->j];
    state->S[state->j] = temp;
    
    return state->S[(state->S[state->i] + state->S[state->j]) % 256];
}

Buffer* rc4_cipher(const uint8_t *data, size_t size, const char *key) {
    if (!key || strlen(key) == 0) {
        fprintf(stderr, "Error: RC4 key is empty\n");
        return NULL;
    }
    
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(size);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = size;
    
    RC4_State state;
    rc4_init(&state, key);
    
    for (size_t i = 0; i < size; i++) {
        buffer->data[i] = data[i] ^ rc4_output(&state);
    }
    
    return buffer;
}
