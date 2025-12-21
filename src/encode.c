#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/encode.h"

// HEX ENCODING

static char hex_to_byte(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return 0;
}

Buffer* decode_hex(const char *hex_str, size_t hex_len) {
    // Enlever les espaces et compter les vrais caractères hex
    size_t valid_chars = 0;
    for (size_t i = 0; i < hex_len; i++) {
        if (isxdigit(hex_str[i])) {
            valid_chars++;
        }
    }
    
    if (valid_chars % 2 != 0) {
        fprintf(stderr, "Error: Invalid hex string (odd length)\n");
        return NULL;
    }
    
    size_t output_size = valid_chars / 2;
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(output_size);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = output_size;
    
    size_t j = 0;
    for (size_t i = 0; i < hex_len && j < output_size; i++) {
        if (isxdigit(hex_str[i])) {
            uint8_t high = hex_to_byte(hex_str[i]);
            // Trouver le prochain caractère hex
            i++;
            while (i < hex_len && !isxdigit(hex_str[i])) i++;
            if (i >= hex_len) break;
            uint8_t low = hex_to_byte(hex_str[i]);
            buffer->data[j++] = (high << 4) | low;
        }
    }
    
    return buffer;
}

Buffer* encode_hex(const uint8_t *data, size_t size) {
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    // 2 caractères hex par byte + null terminator
    buffer->size = size * 2;
    buffer->data = malloc(buffer->size + 1);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    
    const char *hex_chars = "0123456789abcdef";
    for (size_t i = 0; i < size; i++) {
        buffer->data[i * 2] = hex_chars[(data[i] >> 4) & 0xF];
        buffer->data[i * 2 + 1] = hex_chars[data[i] & 0xF];
    }
    buffer->data[buffer->size] = '\0';
    
    return buffer;
}

// BASE64 ENCODING

static const char base64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static int base64_char_value(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

Buffer* encode_base64(const uint8_t *data, size_t size) {
    size_t output_size = ((size + 2) / 3) * 4;
    
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(output_size + 1);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = output_size;
    
    size_t i = 0, j = 0;
    while (i < size) {
        uint32_t octet_a = i < size ? data[i++] : 0;
        uint32_t octet_b = i < size ? data[i++] : 0;
        uint32_t octet_c = i < size ? data[i++] : 0;
        
        uint32_t triple = (octet_a << 16) + (octet_b << 8) + octet_c;
        
        buffer->data[j++] = base64_table[(triple >> 18) & 0x3F];
        buffer->data[j++] = base64_table[(triple >> 12) & 0x3F];
        buffer->data[j++] = base64_table[(triple >> 6) & 0x3F];
        buffer->data[j++] = base64_table[triple & 0x3F];
    }
    
    // Padding
    size_t padding = (3 - (size % 3)) % 3;
    for (size_t p = 0; p < padding; p++) {
        buffer->data[output_size - 1 - p] = '=';
    }
    
    buffer->data[output_size] = '\0';
    return buffer;
}

Buffer* decode_base64(const char *b64_str, size_t b64_len) {
    // Compter les caractères valides (sans padding)
    size_t valid_chars = 0;
    size_t padding = 0;
    
    for (size_t i = 0; i < b64_len; i++) {
        if (b64_str[i] == '=') {
            padding++;
        } else if (!isspace(b64_str[i])) {
            valid_chars++;
        }
    }
    
    if ((valid_chars + padding) % 4 != 0) {
        fprintf(stderr, "Error: Invalid base64 string\n");
        return NULL;
    }
    
    size_t output_size = ((valid_chars + padding) / 4) * 3 - padding;
    
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(output_size);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = output_size;
    
    size_t i = 0, j = 0;
    uint32_t sextet_a, sextet_b, sextet_c, sextet_d;
    
    while (i < b64_len && j < output_size) {
        // Lire 4 caractères base64
        while (i < b64_len && isspace(b64_str[i])) i++;
        if (i >= b64_len) break;
        sextet_a = b64_str[i] == '=' ? 0 : base64_char_value(b64_str[i]);
        i++;
        
        while (i < b64_len && isspace(b64_str[i])) i++;
        if (i >= b64_len) break;
        sextet_b = b64_str[i] == '=' ? 0 : base64_char_value(b64_str[i]);
        i++;
        
        while (i < b64_len && isspace(b64_str[i])) i++;
        if (i >= b64_len) break;
        sextet_c = b64_str[i] == '=' ? 0 : base64_char_value(b64_str[i]);
        i++;
        
        while (i < b64_len && isspace(b64_str[i])) i++;
        if (i >= b64_len) break;
        sextet_d = b64_str[i] == '=' ? 0 : base64_char_value(b64_str[i]);
        i++;
        
        uint32_t triple = (sextet_a << 18) + (sextet_b << 12) + (sextet_c << 6) + sextet_d;
        
        if (j < output_size) buffer->data[j++] = (triple >> 16) & 0xFF;
        if (j < output_size) buffer->data[j++] = (triple >> 8) & 0xFF;
        if (j < output_size) buffer->data[j++] = triple & 0xFF;
    }
    
    return buffer;
}
