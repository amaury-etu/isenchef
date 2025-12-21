#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/file.h"

void free_buffer(Buffer *buffer) {
    if (buffer) {
        if (buffer->data) {
            free(buffer->data);
        }
        free(buffer);
    }
}

Buffer* read_file_raw(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("Error opening input file");
        return NULL;
    }
    
    // Déterminer la taille du fichier
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    if (file_size < 0) {
        fprintf(stderr, "Error: Cannot determine file size\n");
        fclose(fp);
        return NULL;
    }
    
    Buffer *buffer = malloc(sizeof(Buffer));
    if (!buffer) {
        fclose(fp);
        return NULL;
    }
    
    buffer->size = (size_t)file_size;
    buffer->data = malloc(buffer->size);
    if (!buffer->data) {
        free(buffer);
        fclose(fp);
        return NULL;
    }
    
    size_t bytes_read = fread(buffer->data, 1, buffer->size, fp);
    if (bytes_read != buffer->size) {
        fprintf(stderr, "Error: Read %zu bytes, expected %zu\n", bytes_read, buffer->size);
        free_buffer(buffer);
        fclose(fp);
        return NULL;
    }
    
    fclose(fp);
    return buffer;
}

int write_file_raw(const char *filename, Buffer *buffer) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error opening output file");
        return -1;
    }
    
    size_t bytes_written = fwrite(buffer->data, 1, buffer->size, fp);
    if (bytes_written != buffer->size) {
        fprintf(stderr, "Error: Wrote %zu bytes, expected %zu\n", bytes_written, buffer->size);
        fclose(fp);
        return -1;
    }
    
    fclose(fp);
    return 0;
}