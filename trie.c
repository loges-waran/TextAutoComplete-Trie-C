#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "trie.h"

static Trie* create_node() {
    Trie *node = (Trie*)malloc(sizeof(Trie));
    if (!node) return NULL;
    node->is_end = 0;
    for (int i = 0; i < ALPHABET_SIZE; ++i) node->children[i] = NULL;
    return node;
}

Trie* create_trie(void) {
    return create_node();
}

static int char_index(char c) {
    if ('a' <= c && c <= 'z') return c - 'a';
    if ('A' <= c && c <= 'Z') return c - 'A';
    return -1;
}

void insert_word(Trie *root, const char *word) {
    Trie *crawler = root;
    for (size_t i = 0; i < strlen(word); ++i) {
        int idx = char_index(word[i]);
        if (idx < 0) continue; // skip non-alphabet chars
        if (!crawler->children[idx]) crawler->children[idx] = create_node();
        crawler = crawler->children[idx];
    }
    crawler->is_end = 1;
}

int search_word(Trie *root, const char *word) {
    Trie *crawler = root;
    for (size_t i = 0; i < strlen(word); ++i) {
        int idx = char_index(word[i]);
        if (idx < 0) return 0;
        if (!crawler->children[idx]) return 0;
        crawler = crawler->children[idx];
    }
    return crawler && crawler->is_end;
}

// helper to build suggestions
static void dfs_collect(Trie *node, char *buffer, int depth, char ***out_results, int *out_count, int *capacity, int max_results) {
    if (*out_count >= max_results) return;
    if (node->is_end) {
        buffer[depth] = '\0';
        // append copy
        if (*out_count >= *capacity) {
            *capacity *= 2;
            *out_results = (char**)realloc(*out_results, (*capacity) * sizeof(char*));
        }
        (*out_results)[*out_count] = strdup(buffer);
        (*out_count)++;
    }
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        if (node->children[i]) {
            buffer[depth] = 'a' + i;
            dfs_collect(node->children[i], buffer, depth+1, out_results, out_count, capacity, max_results);
            if (*out_count >= max_results) return;
        }
    }
}

void suggestions_for_prefix(Trie *root, const char *prefix, char ***out_results, int *out_count, int max_results) {
    *out_results = NULL;
    *out_count = 0;
    int capacity = 8;
    *out_results = (char**)malloc(capacity * sizeof(char*));

    Trie *crawler = root;
    char cleaned_prefix[128];
    int pd = 0;
    // navigate to end of prefix
    for (size_t i = 0; i < strlen(prefix); ++i) {
        int idx = char_index(prefix[i]);
        if (idx < 0) continue;
        cleaned_prefix[pd++] = tolower((unsigned char)prefix[i]);
        if (!crawler->children[idx]) {
            // no such prefix
            free(*out_results);
            *out_results = NULL;
            *out_count = 0;
            return;
        }
        crawler = crawler->children[idx];
    }
    cleaned_prefix[pd] = '\0';

    // collect words from this node
    char buffer[256];
    strncpy(buffer, cleaned_prefix, sizeof(buffer)-1);
    int depth = strlen(cleaned_prefix);
    dfs_collect(crawler, buffer, depth, out_results, out_count, &capacity, max_results);
}

void free_trie(Trie *root) {
    if (!root) return;
    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        if (root->children[i]) free_trie(root->children[i]);
    }
    free(root);
}