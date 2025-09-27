 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <limits.h>
 #include "../include/trie.h"
 #define ALPHABET_SIZE ((int)UCHAR_MAX + 1) // 256 transitions possibles par état
 struct _trie {
    int maxNode;// Nombre maximal de noeuds
    int nextNode; // Prochain indice libre
    int **transition; // Matrice [maxNode][ALPHABET_SIZE], -1 = absence
    unsigned char*finite; // 1 si état terminal, 0 sinon (unsigned char pour compacité)
 };
 // Allocation d’une matrice remplie à -1
static int **alloc_matrix(int rows, int cols) {
  int **m = (int **)malloc((size_t)rows * sizeof(int *));
  if (!m) return NULL;
  for (int i = 0; i < rows; ++i) {
    m[i] = (int *)malloc((size_t)cols * sizeof(int));
    if (!m[i]) {                 // rollback si échec partiel
      for (int k = 0; k < i; ++k) free(m[k]);
      free(m);
      return NULL;
    }
    for (int j = 0; j < cols; ++j) m[i][j] = -1;  // aucune transition
  }
  return m;
}
 
Trie createTrie(int maxNode) {
  if (maxNode < 1) maxNode = 1;   // au moins la racine
  Trie t = (Trie)malloc(sizeof(*t));
  if (!t) return NULL;

  t->maxNode = maxNode;
  t->nextNode = 1;                // 0 = racine réservée
  t->transition = alloc_matrix(maxNode, ALPHABET_SIZE);
  t->finite = (unsigned char *)calloc((size_t)maxNode, sizeof(unsigned char));

  if (!t->transition || !t->finite) {   // si échec, tout nettoyer
    if (t->transition) {
      for (int i = 0; i < maxNode; ++i) free(t->transition[i]);
      free(t->transition);
    }
    free(t->finite);
    free(t);
    return NULL;
  }
  return t;
}

 void freeTrie(Trie t) {
 if (!t) return;
 if (t->transition) {
 for (int i = 0; i < t->maxNode; ++i) free(t->transition[i]);
 free(t->transition);
 }
 free(t->finite);
 free(t);
 }
 //créer (si besoin) une arête depuis un état avec une lettre
static int add_edge(Trie t, int state, unsigned char letter) {
  int next = t->transition[state][(int)letter];
  if (next != -1) return next;     // existe déjà

  if (t->nextNode >= t->maxNode) {
    fprintf(stderr,"[matrix] Capacité de noeuds atteinte (%d). Insertion partielle.\n", t->maxNode);
    return -1;                     // plus de place
  }

  int newState = t->nextNode++;    // allouer un nouvel état
  t->transition[state][(int)letter] = newState;

  // initialiser la nouvelle ligne à -1
  for (int c = 0; c < ALPHABET_SIZE; ++c) t->transition[newState][c] = -1;
  t->finite[newState] = 0;

  return newState;
}
 //insérer un mot
void insertInTrie(Trie t, const unsigned char *w) {
  if (!t || !w) return;
  int state = 0;                   // partir de la racine
  for (size_t i = 0; w[i] != '\0'; ++i) {
    int nxt = t->transition[state][(int)w[i]];
    if (nxt == -1) {               // pas d'arête ? on la crée
      nxt = add_edge(t, state, w[i]);
      if (nxt == -1) return;       // plus de place → on abandonne proprement
    }
    state = nxt;                   // avancer
  }
  t->finite[state] = 1;            // le dernier état devient terminal (mot présent)
}

 //tester l’existence d’un mot
 int isInTrie(Trie t, const unsigned char *w) {
  if (!t || !w) return 0;
  int state = 0;
  for (size_t i = 0; w[i] != '\0'; ++i) {
    int nxt = t->transition[state][(int)w[i]];
    if (nxt == -1) return 0;       // pas de transition → mot absent
    state = nxt;
  }
  return t->finite[state] ? 1 : 0; // présent seulement si l'état final est terminal
}
