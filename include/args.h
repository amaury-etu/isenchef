#ifndef ARGS_H
#define ARGS_H

#include "types.h"

/**
 * @brief Parse les arguments de la ligne de commande
 * @param argc Nombre d'arguments
 * @param argv Tableau des arguments
 * @param config Pointeur vers la structure Config à remplir
 * @return 0 en cas de succès, 1 si --help, -1 en cas d'erreur
 */
int parse_arguments(int argc, char *argv[], Config *config);

/**
 * @brief Affiche le message d'aide du programme
 * @param prog_name Nom du programme
 */
void print_usage(const char *prog_name);

#endif // ARGS_H
