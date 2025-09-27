# Projet Trie (Matrice et Hachage)

Ce projet implémente une structure de données **trie** en langage C.  
Deux versions sont fournies :
- **Implémentation par matrice** (`trie_matrix.c`)  
- **Implémentation par hachage** (`trie_hash.c`)  

Les deux partagent la même interface (`trie.h`) et peuvent être utilisées avec le programme de démonstration (`main_demo.c`).

---

## Compilation

Assurez-vous d’avoir installé **gcc** ou **clang**.

### Sous Linux / Mac / MinGW
Compilez avec le Makefile :

```bash
make
```

Cela génère :
- `bin/demo_matrix.exe` → version matrice
- `bin/demo_hash.exe`   → version hachage

---

## Exécution

Chaque exécutable attend **2 arguments** :

```
./bin/demo_matrix <mode> <mot>
./bin/demo_hash   <mode> <mot>
```

- `<mode>` peut être :
  - `prefixes` → construit le trie de tous les préfixes du mot
  - `suffixes` → construit le trie de tous les suffixes du mot
  - `factors`  → construit le trie de tous les facteurs (sous-chaînes) du mot
- `<mot>` est le mot de départ (ex: `banana`)

### Exemple

```bash
./bin/demo_matrix prefixes banana
```

Sortie typique :

```
[matrix] maxNode=18, nextNode=7
[matrix] états utilisés=7, transitions=6, finaux=6

Teste des mots (entrée vide pour quitter) :
> ba
OUI
> ban
OUI
> bana
OUI
> banaa
NON
>
```

---

## Modes de test interactif

Après la construction du trie, vous pouvez entrer manuellement des mots pour vérifier leur présence.  
Tapez un mot et appuyez sur **Entrée** → le programme affiche `OUI` ou `NON`.  
Appuyez sur **Entrée vide** pour quitter.

---
