# isenchef

Une boîte à outils permettant d'effectuer des opérations sur un fichier, inspirée de [CyberChef](https://gchq.github.io/CyberChef/).

## Fonctionnalités

### Formats d'encodage supportés
- **RAW** : Données binaires brutes
- **HEX** : Encodage hexadécimal
- **BASE64** : Encodage Base64

### Actions de chiffrement
- **XOR** : Chiffrement XOR avec clé
- **CAESAR** : Chiffrement de César (rotation alphabétique)
- **RC4** : Algorithme de chiffrement par flux RC4

### Actions de transformation
- **UPPERCASE** : Conversion en majuscules
- **LOWERCASE** : Conversion en minuscules
- **REVERSE** : Inversion des données

### Pipeline d'actions
Les actions peuvent être **enchaînées** dans un seul appel pour créer des pipelines complexes.

## Installation

### Cloner le dépôt
```bash
git clone https://github.com/amaury-etu/isenchef.git && cd isenchef
```

### Compilation du projet
```bash
# Configuration
meson setup builddir

# Compilation
meson compile -C builddir
```

## Utilisation

### Syntaxe générale
```bash
./builddir/isenchef [options]
```

### Options disponibles
```
-i, --in <file>              Fichier d'entrée (obligatoire)
-o, --out <file>             Fichier de sortie (optionnel, défaut: stdout)
-f, --input-format <format>  Format d'entrée: raw, hex, base64 (défaut: raw)
-F, --output-format <format> Format de sortie: raw, hex, base64 (défaut: raw)
-a, --action <action>        Action à appliquer (voir ci-dessous)
-v, --verbose                Mode verbose
-h, --help                   Afficher l'aide
```

### Actions disponibles
```
XOR         - Chiffrement XOR (requiert --xorkey)
CAESAR      - Chiffrement de César (requiert --shift)
RC4         - Chiffrement RC4 (requiert --rc4key)
UPPERCASE   - Conversion en majuscules
LOWERCASE   - Conversion en minuscules
REVERSE     - Inversion des données
```

### Paramètres des actions
```
--xorkey <key>     Clé pour XOR (string)
--shift <n>        Décalage pour Caesar (entier)
--rc4key <key>     Clé pour RC4 (string)
```

## Exemples d'utilisation

#### 1. Encodage simple (raw → base64)
```bash
./builddir/isenchef --in tests/inputs/input.raw --output-format base64
```

#### 2. Décodage hexadécimal → raw
```bash
./builddir/isenchef --in tests/inputs/input.hex --input-format hex
```

#### 3. Conversion de formats (base64 → hex)
```bash
./builddir/isenchef --in tests/inputs/input.b64 --input-format base64 --output-format hex
```

#### 4. Chiffrement XOR + encodage hexadécimal
```bash
./builddir/isenchef --in tests/inputs/input.raw --xorkey "secret" --action XOR --output-format hex
```

#### 5. Chiffrement de César (ROT13)
```bash
./builddir/isenchef --in tests/inputs/input.raw --shift 13 --action CAESAR
```

#### 6. Pipeline d'actions multiples (UPPERCASE → XOR → base64)
```bash
./builddir/isenchef --in tests/inputs/input.raw --action UPPERCASE --xorkey "secret" --action XOR --output-format base64
```