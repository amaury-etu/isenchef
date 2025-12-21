#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include "../include/args.h"

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s [options]\n", prog_name);
    fprintf(stderr, "\nOptions:\n");
    fprintf(stderr, "  -i, --in <file>              Input file\n");
    fprintf(stderr, "  -o, --out <file>             Output file\n");
    fprintf(stderr, "  -f, --input-format <format>  Input format: raw, hex, base64 (default: raw)\n");
    fprintf(stderr, "  -F, --output-format <format> Output format: raw, hex, base64 (default: raw)\n");
    fprintf(stderr, "  -a, --action <action>        Action to apply (see below)\n");
    fprintf(stderr, "  -v, --verbose                Verbose mode\n");
    fprintf(stderr, "  -h, --help                   Show this help message\n");
    
    fprintf(stderr, "\nActions:\n");
    fprintf(stderr, "  XOR         - XOR cipher (requires --xorkey)\n");
    fprintf(stderr, "  CAESAR      - Caesar cipher (requires --shift)\n");
    fprintf(stderr, "  RC4         - RC4 cipher (requires --rc4key)\n");
    fprintf(stderr, "  UPPERCASE   - Convert to uppercase\n");
    fprintf(stderr, "  LOWERCASE   - Convert to lowercase\n");
    fprintf(stderr, "  REVERSE     - Reverse data\n");
    
    fprintf(stderr, "\nAction Parameters:\n");
    fprintf(stderr, "  --xorkey <key>     XOR key (string)\n");
    fprintf(stderr, "  --shift <n>        Caesar cipher shift (integer)\n");
    fprintf(stderr, "  --rc4key <key>     RC4 key (string)\n");
}

Format parse_format(const char *format_str) {
    if (strcmp(format_str, "hex") == 0) {
        return FORMAT_HEX;
    } else if (strcmp(format_str, "base64") == 0) {
        return FORMAT_BASE64;
    } else if (strcmp(format_str, "raw") == 0) {
        return FORMAT_RAW;
    }
    return FORMAT_RAW; // default
}

ActionType parse_action(const char *action_str) {
    if (strcmp(action_str, "XOR") == 0) {
        return ACTION_XOR;
    } else if (strcmp(action_str, "CAESAR") == 0) {
        return ACTION_CAESAR;
    } else if (strcmp(action_str, "RC4") == 0) {
        return ACTION_RC4;
    } else if (strcmp(action_str, "UPPERCASE") == 0) {
        return ACTION_UPPERCASE;
    } else if (strcmp(action_str, "LOWERCASE") == 0) {
        return ACTION_LOWERCASE;
    } else if (strcmp(action_str, "REVERSE") == 0) {
        return ACTION_REVERSE;
    }
    return ACTION_NONE;
}

int parse_arguments(int argc, char *argv[], Config *config) {
    // Initialisation par défaut
    config->input_file = NULL;
    config->output_file = NULL;
    config->input_format = FORMAT_RAW;
    config->output_format = FORMAT_RAW;
    config->action_count = 0;
    config->verbose = false;
    
    // Variables temporaires pour l'action en cours
    char *current_xor_key = NULL;
    int current_caesar_shift = 0;
    char *current_rc4_key = NULL;
    
    int opt;
    int option_index = 0;
    
    static struct option long_options[] = {
        {"in",             required_argument, 0, 'i'},
        {"out",            required_argument, 0, 'o'},
        {"input-format",   required_argument, 0, 'f'},
        {"output-format",  required_argument, 0, 'F'},
        {"action",         required_argument, 0, 'a'},
        {"xorkey",         required_argument, 0, 'x'},
        {"shift",          required_argument, 0, 's'},
        {"rc4key",         required_argument, 0, 'r'},
        {"verbose",        no_argument,       0, 'v'},
        {"help",           no_argument,       0, 'h'},
        {0, 0, 0, 0}
    };
    
    while ((opt = getopt_long(argc, argv, "i:o:f:F:a:x:s:r:vh", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'i':
                config->input_file = optarg;
                break;
            case 'o':
                config->output_file = optarg;
                break;
            case 'f':
                config->input_format = parse_format(optarg);
                break;
            case 'F':
                config->output_format = parse_format(optarg);
                break;
            case 'a': {
                ActionType action_type = parse_action(optarg);
                if (action_type == ACTION_NONE) {
                    fprintf(stderr, "Error: Unknown action '%s'\n", optarg);
                    return -1;
                }
                
                // Ajouter l'action avec ses paramètres
                if (config->action_count >= MAX_ACTIONS) {
                    fprintf(stderr, "Error: Too many actions (max %d)\n", MAX_ACTIONS);
                    return -1;
                }
                
                config->actions[config->action_count].type = action_type;
                config->actions[config->action_count].xor_key = current_xor_key;
                config->actions[config->action_count].caesar_shift = current_caesar_shift;
                config->actions[config->action_count].rc4_key = current_rc4_key;
                config->action_count++;
                
                // Réinitialiser les paramètres pour la prochaine action
                current_xor_key = NULL;
                current_caesar_shift = 0;
                current_rc4_key = NULL;
                break;
            }
            case 'x':
                current_xor_key = optarg;
                break;
            case 's':
                current_caesar_shift = atoi(optarg);
                break;
            case 'r':
                current_rc4_key = optarg;
                break;
            case 'v':
                config->verbose = true;
                break;
            case 'h':
                print_usage(argv[0]);
                return 1;
            default:
                print_usage(argv[0]);
                return -1;
        }
    }
    
    // Validation
    if (config->input_file == NULL) {
        fprintf(stderr, "Error: Input file is required (--in)\n");
        return -1;
    }
    
    // Validation des paramètres d'action
    for (int i = 0; i < config->action_count; i++) {
        if (config->actions[i].type == ACTION_XOR && config->actions[i].xor_key == NULL) {
            fprintf(stderr, "Error: XOR action requires --xorkey parameter\n");
            return -1;
        }
        
        if (config->actions[i].type == ACTION_RC4 && config->actions[i].rc4_key == NULL) {
            fprintf(stderr, "Error: RC4 action requires --rc4key parameter\n");
            return -1;
        }
    }
    
    return 0;
}
