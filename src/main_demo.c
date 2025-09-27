#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "../include/trie.h"

// Affichage de l'usage du programme
static void usage(const char *prog) {
    fprintf(stderr,
        "Usage:\n"
        "  %s prefixes <mot>\n"
        "  %s suffixes <mot>\n"
        "  %s factors  <mot>\n",
        prog, prog, prog);
}

// Construction du trie des préfixes d’un mot
static void build_prefix_trie(Trie t, const unsigned char *w) {
    size_t n = strlen((const char *)w);
    for (size_t len = 1; len <= n; ++len) {
        unsigned char *tmp = (unsigned char *)malloc(len + 1);
        memcpy(tmp, w, len);
        tmp[len] = '\0';
        insertInTrie(t, tmp);
        free(tmp);
    }
}

// Construction du trie des suffixes d’un mot
static void build_suffix_trie(Trie t, const unsigned char *w) {
    size_t n = strlen((const char *)w);
    for (size_t i = 0; i < n; ++i) {
        size_t len = n - i;
        unsigned char *tmp = (unsigned char *)malloc(len + 1);
        memcpy(tmp, w + i, len);
        tmp[len] = '\0';
        insertInTrie(t, tmp);
        free(tmp);
    }
}

// Construction du trie de tous les facteurs (sous-chaînes) d’un mot
static void build_factor_trie(Trie t, const unsigned char *w) {
    size_t n = strlen((const char *)w);
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j <= n; ++j) {
            unsigned char *tmp = (unsigned char *)malloc(j - i + 1);
            memcpy(tmp, w + i, j - i);
            tmp[j - i] = '\0';
            insertInTrie(t, tmp);
            free(tmp);
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 3) {
        usage(argv[0]);
        return 1;
    }

    const char *mode = argv[1];
    const unsigned char *word = (const unsigned char *)argv[2];

    // Capacité *grossière* : nombre de nœuds suffisant pour la plupart des cas.
    // Pour un mot de taille n :
    // - Préfixes  : au plus n+1 états
    // - Suffixes  : au plus n+1 états
    // - Facteurs  : au plus n(n+1)/2 transitions, mais nombre d'états borné par n+1
    // On prend n+1 + marge pour la factorisation.
    int n = (int)strlen((const char *)word);
    int maxNode = (n + 1) * 3; // marge de sécurité

    Trie t = createTrie(maxNode);
    if (!t) {
        fprintf(stderr, "Échec createTrie\n");
        return 1;
    }

    if (strcmp(mode, "prefixes") == 0) {
        build_prefix_trie(t, word);
    } else if (strcmp(mode, "suffixes") == 0) {
        build_suffix_trie(t, word);
    } else if (strcmp(mode, "factors") == 0) {
        build_factor_trie(t, word);
    } else {
        usage(argv[0]);
        freeTrie(t);
        return 1;
    }

    trieDebugPrint(t);

    // Petite vérification interactive
    char buf[1024];
    printf("\nTeste des mots (entrée vide pour quitter) :\n");
    while (1) {
        printf("> ");
        if (!fgets(buf, sizeof buf, stdin)) break;
        size_t len = strlen(buf);
        if (len && buf[len - 1] == '\n') buf[len - 1] = '\0';
        if (buf[0] == '\0') break;
        printf("%s\n", isInTrie(t, (unsigned char *)buf) ? "OUI" : "NON");
    }

    freeTrie(t);
    return 0;
}
