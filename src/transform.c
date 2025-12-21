#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "../include/transform.h"

// UPPERCASE

Buffer* to_uppercase(const uint8_t *data, size_t size) {
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(size);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = size;
    
    for (size_t i = 0; i < size; i++) {
        buffer->data[i] = toupper(data[i]);
    }
    
    return buffer;
}

// LOWERCASE

Buffer* to_lowercase(const uint8_t *data, size_t size) {
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(size);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = size;
    
    for (size_t i = 0; i < size; i++) {
        buffer->data[i] = tolower(data[i]);
    }
    
    return buffer;
}

// REVERSE

Buffer* reverse_data(const uint8_t *data, size_t size) {
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) return NULL;
    
    buffer->data = malloc(size);
    if (!buffer->data) {
        free(buffer);
        return NULL;
    }
    buffer->size = size;
    
    for (size_t i = 0; i < size; i++) {
        buffer->data[i] = data[size - 1 - i];
    }
    
    return buffer;
}
