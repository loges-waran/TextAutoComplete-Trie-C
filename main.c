#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "trie.h"

#define MAX_INPUT 128

void load_words_from_file(Trie *root, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Could not open %s. Starting with empty dictionary.\n", filename);
        return;
    }
    char word[128];
    while (fgets(word, sizeof(word), fp)) {
        // remove newline and carriage return
        word[strcspn(word, "\r\n")] = 0;
        if (strlen(word) > 0) insert_word(root, word);
    }
    fclose(fp);
}

int main() {
    Trie *root = create_trie();
    printf("Text Auto-Completion (C - Trie)\n");
    printf("Loading words from words.txt ...\n");
    load_words_from_file(root, "words.txt");
    printf("Loaded. Type a prefix and press Enter to see suggestions.\n");
    printf("Commands:\n  :add <word>    -> add a new word to the trie\n  :exit          -> quit program\n\n");

    char input[MAX_INPUT];
    while (1) {
        printf("Enter prefix> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        // trim newline
        input[strcspn(input, "\r\n")] = 0;
        if (strlen(input) == 0) continue;

        if (strncmp(input, ":exit", 5) == 0) break;
        if (strncmp(input, ":add ", 5) == 0) {
            char *w = input + 5;
            insert_word(root, w);
            printf("Added word: %s\n", w);
            continue;
        }

        // get suggestions
        char **results = NULL;
        int count = 0;
        int max_suggestions = 10;
        suggestions_for_prefix(root, input, &results, &count, max_suggestions);

        if (count == 0) {
            printf("No suggestions found for prefix \"%s\".\n", input);
        } else {
            printf("Suggestions (%d):\n", count);
            for (int i = 0; i < count; ++i) {
                printf("  %d. %s\n", i+1, results[i]);
                free(results[i]);
            }
            free(results);
        }
    }

    free_trie(root);
    printf("Goodbye.\n");
    return 0;
}