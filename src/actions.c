#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/actions.h"
#include "../include/cipher.h"
#include "../include/transform.h"
#include "../include/file.h"

// Système extensible d'actions (évite les chaînes de if)
// Utilise un tableau de pointeurs de fonction

// Fonctions wrapper pour adapter les signatures
typedef Buffer* (*ActionFunction)(const uint8_t*, size_t, Action*);

static Buffer* action_xor_wrapper(const uint8_t *data, size_t size, Action *action) {
    return xor_cipher(data, size, action->xor_key);
}

static Buffer* action_caesar_wrapper(const uint8_t *data, size_t size, Action *action) {
    return caesar_cipher(data, size, action->caesar_shift);
}

static Buffer* action_rc4_wrapper(const uint8_t *data, size_t size, Action *action) {
    return rc4_cipher(data, size, action->rc4_key);
}

static Buffer* action_uppercase_wrapper(const uint8_t *data, size_t size, Action *action) {
    (void)action; // Unused
    return to_uppercase(data, size);
}

static Buffer* action_lowercase_wrapper(const uint8_t *data, size_t size, Action *action) {
    (void)action; // Unused
    return to_lowercase(data, size);
}

static Buffer* action_reverse_wrapper(const uint8_t *data, size_t size, Action *action) {
    (void)action; // Unused
    return reverse_data(data, size);
}

// Table de dispatch - facilement extensible
static ActionFunction action_table[] = {
    [ACTION_NONE] = NULL,
    [ACTION_XOR] = action_xor_wrapper,
    [ACTION_CAESAR] = action_caesar_wrapper,
    [ACTION_RC4] = action_rc4_wrapper,
    [ACTION_UPPERCASE] = action_uppercase_wrapper,
    [ACTION_LOWERCASE] = action_lowercase_wrapper,
    [ACTION_REVERSE] = action_reverse_wrapper,
};

Buffer* apply_actions(Buffer *input, Config *config) {
    // Pas d'actions, copier simplement les données
    if (config->action_count == 0) {
        Buffer *output = malloc(sizeof(Buffer));
        if (!output) return NULL;
        
        output->size = input->size;
        output->data = malloc(output->size);
        if (!output->data) {
            free(output);
            return NULL;
        }
        
        memcpy(output->data, input->data, input->size);
        return output;
    }
    
    // Appliquer chaque action séquentiellement
    Buffer *current = input;
    Buffer *next = NULL;
    
    for (int i = 0; i < config->action_count; i++) {
        Action *action = &config->actions[i];
        
        // Vérifier que l'action est valide
        if (action->type >= sizeof(action_table) / sizeof(action_table[0]) || 
            action_table[action->type] == NULL) {
            fprintf(stderr, "Error: Invalid or unimplemented action\n");
            if (current != input) free_buffer(current);
            return NULL;
        }
        
        // Appliquer l'action
        next = action_table[action->type](current->data, current->size, action);
        
        // Libérer le buffer intermédiaire (sauf le buffer d'entrée original)
        if (current != input) {
            free_buffer(current);
        }
        
        if (!next) {
            fprintf(stderr, "Error: Action %d failed\n", i);
            return NULL;
        }
        
        current = next;
    }
    
    return current;
}
