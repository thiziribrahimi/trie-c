#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "../include/trie.h"


typedef struct _list {
    int startNode;           // état de départ
    int targetNode;          // état cible
    unsigned char letter;    // étiquette de la transition
    struct _list *next;      // maillon suivant (chaînage)
} *List;

struct _trie {
    int maxNode;             // nombre max de nœuds
    int nextNode;            // prochain indice libre (0 = racine déjà créée)
    List *transition;        // table de hachage : tableau de listes chaînées
    unsigned char *finite;   // états finaux : 1 si terminal, 0 sinon
    int hashSize;            // taille de la table de hachage
};

// Choix de la taille de table de hachage (heuristique simple)
static int choose_hash_size(int maxNode) {
    // Vise un facteur de charge raisonnable
    int hs = maxNode * 8;
    if (hs < 32) hs = 32;
    return hs;
}

// Fonction de hachage (mélange état + lettre)
static size_t hkey(struct _trie *t, int state, unsigned char letter) {
    // size_t pour éviter des débordements intermédiaires éventuels
    return ( ( (size_t)state * 257u ) ^ (size_t)letter ) % (size_t)t->hashSize;
}


Trie createTrie(int maxNode) {
    if (maxNode < 1) maxNode = 1;

    struct _trie *t = (struct _trie *)malloc(sizeof(*t));
    if (!t) return NULL;

    t->maxNode  = maxNode;
    t->nextNode = 1; // 0 = racine
    t->hashSize = choose_hash_size(maxNode);

    t->transition = (List *)calloc((size_t)t->hashSize, sizeof(List));
    t->finite     = (unsigned char *)calloc((size_t)maxNode, sizeof(unsigned char));

    if (!t->transition || !t->finite) {
        free(t->transition);
        free(t->finite);
        free(t);
        return NULL;
    }

    return (Trie)t;
}

void freeTrie(Trie T) {
    if (!T) return;

    struct _trie *t = (struct _trie *)T;

    if (t->transition) {
        for (int i = 0; i < t->hashSize; ++i) {
            List p = t->transition[i];
            while (p) {
                List nxt = p->next;
                free(p);
                p = nxt;
            }
        }
        free(t->transition);
    }

    free(t->finite);
    free(t);
}

// Recherche d’une arête (state, letter) → targetNode ou -1 si absente
static int find_edge(struct _trie *t, int state, unsigned char letter) {
    size_t idx = hkey(t, state, letter);
    for (List p = t->transition[idx]; p; p = p->next) {
        if (p->startNode == state && p->letter == letter)
            return p->targetNode;
    }
    return -1;
}

// Ajout d’une arête (state, letter) en créant un nouvel état si nécessaire
static int add_edge(struct _trie *t, int state, unsigned char letter) {
    int existing = find_edge(t, state, letter);
    if (existing != -1) return existing; // déjà présent

    if (t->nextNode >= t->maxNode) {
        fprintf(stderr, "[hash] Capacité de noeuds atteinte (%d). Insertion partielle.\n", t->maxNode);
        return -1;
    }

    int newState = t->nextNode++;

    size_t idx = hkey(t, state, letter);
    List cell = (List)malloc(sizeof(*cell));
    if (!cell) return -1;

    cell->startNode = state;
    cell->targetNode = newState;
    cell->letter = letter;
    cell->next = t->transition[idx];
    t->transition[idx] = cell;

    t->finite[newState] = 0;
    return newState;
}

void insertInTrie(Trie T, const unsigned char *w) {
    if (!T || !w) return;

    struct _trie *t = (struct _trie *)T;
    int state = 0;

    for (size_t i = 0; w[i] != '\0'; ++i) {
        int nxt = find_edge(t, state, w[i]);
        if (nxt == -1) {
            nxt = add_edge(t, state, w[i]);
            if (nxt == -1) return; // plus de place
        }
        state = nxt;
    }

    t->finite[state] = 1; // marquer l’état final
}

int isInTrie(Trie T, const unsigned char *w) {
    if (!T || !w) return 0;

    struct _trie *t = (struct _trie *)T;
    int state = 0;

    for (size_t i = 0; w[i] != '\0'; ++i) {
        int nxt = find_edge(t, state, w[i]);
        if (nxt == -1) return 0;
        state = nxt;
    }

    return t->finite[state] ? 1 : 0;
}
