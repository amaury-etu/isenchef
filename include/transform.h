#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "types.h"

/**
 * @brief Convertit les données en majuscules
 * @param data Données à convertir
 * @param size Taille des données
 * @return Pointeur vers Buffer contenant les données converties, NULL en cas d'erreur
 */
Buffer* to_uppercase(const uint8_t *data, size_t size);

/**
 * @brief Convertit les données en minuscules
 * @param data Données à convertir
 * @param size Taille des données
 * @return Pointeur vers Buffer contenant les données converties, NULL en cas d'erreur
 */
Buffer* to_lowercase(const uint8_t *data, size_t size);

/**
 * @brief Inverse l'ordre des données
 * @param data Données à inverser
 * @param size Taille des données
 * @return Pointeur vers Buffer contenant les données inversées, NULL en cas d'erreur
 */
Buffer* reverse_data(const uint8_t *data, size_t size);

#endif // TRANSFORM_H
