#ifndef ENCODE_H
#define ENCODE_H

#include "types.h"

/**
 * @brief Décode une chaîne hexadécimale en données binaires
 * @param hex_str Chaîne hexadécimale (supporte les espaces)
 * @param hex_len Longueur de la chaîne hexadécimale
 * @return Pointeur vers Buffer contenant les données décodées, NULL en cas d'erreur
 */
Buffer* decode_hex(const char *hex_str, size_t hex_len);

/**
 * @brief Encode des données binaires en hexadécimal
 * @param data Données binaires à encoder
 * @param size Taille des données
 * @return Pointeur vers Buffer contenant la chaîne hex, NULL en cas d'erreur
 */
Buffer* encode_hex(const uint8_t *data, size_t size);

/**
 * @brief Décode une chaîne Base64 en données binaires
 * @param b64_str Chaîne Base64 (supporte les espaces et retours à la ligne)
 * @param b64_len Longueur de la chaîne Base64
 * @return Pointeur vers Buffer contenant les données décodées, NULL en cas d'erreur
 */
Buffer* decode_base64(const char *b64_str, size_t b64_len);

/**
 * @brief Encode des données binaires en Base64
 * @param data Données binaires à encoder
 * @param size Taille des données
 * @return Pointeur vers Buffer contenant la chaîne Base64, NULL en cas d'erreur
 */
Buffer* encode_base64(const uint8_t *data, size_t size);

#endif // ENCODE_H
