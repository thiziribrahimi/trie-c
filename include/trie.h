 #ifndef TRIE_H
 #define TRIE_H
 #include <limits.h>   // UCHAR_MAX
 #include <stddef.h>   // size_t

 typedef struct _trie *Trie; // type opaque
 // Crée un trie avec une capacité maximale de noeuds (au moins 1 pour la racine).
 // Retourne NULL en cas d'erreur d'allocation.
 Trie createTrie(int maxNode);
 // Libère toute la mémoire du trie.
 void freeTrie(Trie t);
 // Insère un mot dans le trie.
 // Le mot est une chaîne terminée par '\0' (unsigned char *).
 void insertInTrie(Trie t, const unsigned char *w);
 // Teste si un mot est contenu dans le trie. Retourne 1 si oui, 0 sinon.
 int isInTrie(Trie t, const unsigned char *w);

 #endif 