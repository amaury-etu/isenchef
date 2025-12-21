#ifndef FILE_H
#define FILE_H

#include "types.h"

/**
 * @brief Lit un fichier en mode binaire brut
 * @param filename Chemin du fichier à lire
 * @return Pointeur vers Buffer contenant les données, NULL en cas d'erreur
 */
Buffer* read_file_raw(const char *filename);

/**
 * @brief Écrit un buffer dans un fichier en mode binaire
 * @param filename Chemin du fichier de destination
 * @param buffer Buffer contenant les données à écrire
 * @return 0 en cas de succès, -1 en cas d'erreur
 */
int write_file_raw(const char *filename, Buffer *buffer);

/**
 * @brief Libère la mémoire d'un Buffer
 * @param buffer Pointeur vers le Buffer à libérer
 */
void free_buffer(Buffer *buffer);

#endif // FILE_H
