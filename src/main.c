#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/args.h"
#include "../include/file.h"
#include "../include/encode.h"
#include "../include/actions.h"

int main(int argc, char *argv[]) {
    Config config;
    
    // Parser les arguments
    int parse_result = parse_arguments(argc, argv, &config);
    if (parse_result != 0) {
        if (parse_result == 1) {
            // L'aide a été affichée
            return 0;
        }
        return 1;
    }
    
    if (config.verbose) {
        printf("Input file: %s\n", config.input_file);
        printf("Input format: %d\n", config.input_format);
        printf("Output format: %d\n", config.output_format);
        if (config.action_count > 0) {
            printf("Actions: %d\n", config.action_count);
        }
    }
    
    // Étape 1: Lire le fichier
    Buffer *input_buffer = read_file_raw(config.input_file);
    if (!input_buffer) {
        fprintf(stderr, "Error: Failed to read input file\n");
        return 1;
    }
    
    // Étape 2: Décoder le format d'entrée
    Buffer *decoded_buffer = NULL;
    switch (config.input_format) {
        case FORMAT_RAW:
            decoded_buffer = input_buffer;
            input_buffer = NULL; // Transférer la propriété
            break;
            
        case FORMAT_HEX:
            decoded_buffer = decode_hex((char*)input_buffer->data, input_buffer->size);
            free_buffer(input_buffer);
            if (!decoded_buffer) {
                fprintf(stderr, "Error: Failed to decode hex input\n");
                return 1;
            }
            break;
            
        case FORMAT_BASE64:
            decoded_buffer = decode_base64((char*)input_buffer->data, input_buffer->size);
            free_buffer(input_buffer);
            if (!decoded_buffer) {
                fprintf(stderr, "Error: Failed to decode base64 input\n");
                return 1;
            }
            break;
    }
    
    if (config.verbose) {
        printf("Decoded %zu bytes\n", decoded_buffer->size);
    }
    
    // Étape 3: Appliquer les actions
    Buffer *processed_buffer = apply_actions(decoded_buffer, &config);
    free_buffer(decoded_buffer);
    if (!processed_buffer) {
        fprintf(stderr, "Error: Failed to apply action\n");
        return 1;
    }
    
    if (config.verbose) {
        printf("Processed %zu bytes\n", processed_buffer->size);
    }
    
    // Étape 4: Encoder le format de sortie
    Buffer *encoded_buffer = NULL;
    switch (config.output_format) {
        case FORMAT_RAW:
            encoded_buffer = processed_buffer;
            processed_buffer = NULL; // Transférer la propriété
            break;
            
        case FORMAT_HEX:
            encoded_buffer = encode_hex(processed_buffer->data, processed_buffer->size);
            free_buffer(processed_buffer);
            if (!encoded_buffer) {
                fprintf(stderr, "Error: Failed to encode hex output\n");
                return 1;
            }
            break;
            
        case FORMAT_BASE64:
            encoded_buffer = encode_base64(processed_buffer->data, processed_buffer->size);
            free_buffer(processed_buffer);
            if (!encoded_buffer) {
                fprintf(stderr, "Error: Failed to encode base64 output\n");
                return 1;
            }
            break;
    }
    
    // Étape 5: Écrire le résultat
    int write_result;
    if (config.output_file) {
        write_result = write_file_raw(config.output_file, encoded_buffer);
        if (write_result != 0) {
            fprintf(stderr, "Error: Failed to write output file\n");
            free_buffer(encoded_buffer);
            return 1;
        }
        if (config.verbose) {
            printf("Written %zu bytes to %s\n", encoded_buffer->size, config.output_file);
        }
    } else {
        // Écrire sur stdout
        fwrite(encoded_buffer->data, 1, encoded_buffer->size, stdout);
    }
    
    free_buffer(encoded_buffer);
    
    if (config.verbose) {
        printf("Done!\n");
    }
    
    return 0;
}