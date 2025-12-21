#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/**
 * @brief Formats d'encodage supportés
 */
typedef enum {
    FORMAT_RAW,     /**< Binaire brut */
    FORMAT_HEX,     /**< Hexadécimal */
    FORMAT_BASE64   /**< Base64 */
} Format;

/**
 * @brief Types d'actions supportées
 */
typedef enum {
    ACTION_NONE,       /**< Aucune action */
    ACTION_XOR,        /**< Chiffrement XOR */
    ACTION_CAESAR,     /**< Chiffrement de César */
    ACTION_RC4,        /**< Chiffrement RC4 */
    ACTION_UPPERCASE,  /**< Conversion en majuscules */
    ACTION_LOWERCASE,  /**< Conversion en minuscules */
    ACTION_REVERSE     /**< Inversion des données */
} ActionType;

/**
 * @brief Structure pour stocker des données binaires
 */
typedef struct {
    uint8_t *data;  /**< Pointeur vers les données */
    size_t size;    /**< Taille des données en octets */
} Buffer;

/**
 * @brief Nombre maximum d'actions dans un pipeline
 */
#define MAX_ACTIONS 32

/**
 * @brief Structure représentant une action avec ses paramètres
 */
typedef struct {
    ActionType type;        /**< Type d'action */
    char *xor_key;          /**< Clé pour XOR (peut être NULL) */
    int caesar_shift;       /**< Décalage pour César */
    char *rc4_key;          /**< Clé pour RC4 (peut être NULL) */
} Action;

/**
 * @brief Configuration globale du programme
 */
typedef struct {
    char *input_file;           /**< Fichier d'entrée */
    char *output_file;          /**< Fichier de sortie (NULL = stdout) */
    Format input_format;        /**< Format d'entrée */
    Format output_format;       /**< Format de sortie */
    
    Action actions[MAX_ACTIONS]; /**< Tableau des actions à appliquer */
    int action_count;            /**< Nombre d'actions dans le pipeline */
    
    bool verbose;                /**< Mode verbose */
} Config;

#endif // TYPES_H
