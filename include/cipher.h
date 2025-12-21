#ifndef CIPHER_H
#define CIPHER_H

#include "types.h"

/**
 * @brief Chiffre/déchiffre des données avec XOR
 * @param data Données à chiffrer
 * @param size Taille des données
 * @param key Clé XOR (chaîne de caractères)
 * @return Pointeur vers Buffer contenant les données chiffrées, NULL en cas d'erreur
 * @note XOR est symétrique: chiffrer deux fois redonne l'original
 */
Buffer* xor_cipher(const uint8_t *data, size_t size, const char *key);

/**
 * @brief Applique le chiffrement de César (rotation alphabétique)
 * @param data Données à chiffrer
 * @param size Taille des données
 * @param shift Décalage (positif ou négatif)
 * @return Pointeur vers Buffer contenant les données chiffrées, NULL en cas d'erreur
 * @note Seuls les caractères alphabétiques sont affectés
 */
Buffer* caesar_cipher(const uint8_t *data, size_t size, int shift);

/**
 * @brief Chiffre/déchiffre des données avec RC4
 * @param data Données à chiffrer
 * @param size Taille des données
 * @param key Clé RC4 (chaîne de caractères)
 * @return Pointeur vers Buffer contenant les données chiffrées, NULL en cas d'erreur
 * @note RC4 est symétrique: chiffrer deux fois redonne l'original
 */
Buffer* rc4_cipher(const uint8_t *data, size_t size, const char *key);

#endif // CIPHER_H
