#ifndef ACTIONS_H
#define ACTIONS_H

#include "types.h"

/**
 * @brief Applique un pipeline d'actions sur un buffer
 * @param input Buffer d'entrée
 * @param config Configuration contenant la liste des actions à appliquer
 * @return Pointeur vers Buffer contenant le résultat final, NULL en cas d'erreur
 * @note Les actions sont appliquées séquentiellement dans l'ordre
 */
Buffer* apply_actions(Buffer *input, Config *config);

#endif // ACTIONS_H
