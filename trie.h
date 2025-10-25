#ifndef TRIE_H
#define TRIE_H

#define ALPHABET_SIZE 26

typedef struct Trie {
    struct Trie *children[ALPHABET_SIZE];
    int is_end;
} Trie;

Trie* create_trie(void);
void insert_word(Trie *root, const char *word);
int search_word(Trie *root, const char *word);
void suggestions_for_prefix(Trie *root, const char *prefix, char ***out_results, int *out_count, int max_results);
void free_trie(Trie *root);

#endif // TRIE_H