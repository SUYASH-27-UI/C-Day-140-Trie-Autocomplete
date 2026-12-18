
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET 26
#define MAX_WORD 50
#define MAX_SUGGESTIONS 10

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET];
    int isEnd;
} TrieNode;

TrieNode *createNode() {
    TrieNode *node = calloc(1, sizeof(TrieNode));

    if (node == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    return node;
}

int getIndex(char ch) {
    ch = (char)tolower((unsigned char)ch);

    if (ch < 'a' || ch > 'z') {
        return -1;
    }

    return ch - 'a';
}

int insertWord(TrieNode *root, const char *word) {
    TrieNode *current = root;

    if (strlen(word) == 0 || strlen(word) >= MAX_WORD) {
        return 0;
    }

    for (int i = 0; word[i] != '\0'; i++) {
        int index = getIndex(word[i]);

        if (index == -1) {
            return 0;
        }

        if (current->children[index] == NULL) {
            current->children[index] = createNode();
        }

        current = current->children[index];
    }

    current->isEnd = 1;
    return 1;
}

TrieNode *searchPrefix(TrieNode *root, const char *prefix) {
    TrieNode *current = root;

    for (int i = 0; prefix[i] != '\0'; i++) {
        int index = getIndex(prefix[i]);

        if (index == -1 || current->children[index] == NULL) {
            return NULL;
        }

        current = current->children[index];
    }

    return current;
}

void suggestWords(
    TrieNode *node,
    char word[],
    int length,
    int *count
) {
    if (node == NULL || *count >= MAX_SUGGESTIONS) {
        return;
    }

    if (node->isEnd) {
        word[length] = '\0';
        printf("%s\n", word);
        (*count)++;
    }

    if (length >= MAX_WORD - 1) {
        return;
    }

    for (int i = 0; i < ALPHABET; i++) {
        if (node->children[i] != NULL) {
            word[length] = (char)('a' + i);

            suggestWords(
                node->children[i],
                word,
                length + 1,
                count
            );
        }
    }
}

void removeNewline(char *text) {
    text[strcspn(text, "\n")] = '\0';
}

int main() {
    TrieNode *root = createNode();
    char word[MAX_WORD];
    char input[20];
    int choice;

    while (1) {
        printf("\n===== TRIE DICTIONARY =====\n");
        printf("1. Insert Word\n");
        printf("2. Search Word\n");
        printf("3. Autocomplete\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        if (sscanf(input, "%d", &choice) != 1) {
            printf("Invalid choice.\n");
            continue;
        }

        if (choice == 0) {
            printf("Program terminated.\n");
            break;
        }

        if (choice == 1) {
            printf("Enter word: ");

            if (fgets(word, sizeof(word), stdin) == NULL) {
                break;
            }

            removeNewline(word);

            if (insertWord(root, word)) {
                printf("Word inserted successfully.\n");
            } else {
                printf("Use only letters a-z, up to 49 characters.\n");
            }
        }

        else if (choice == 2) {
            printf("Enter word to search: ");

            if (fgets(word, sizeof(word), stdin) == NULL) {
                break;
            }

            removeNewline(word);

            TrieNode *result = searchPrefix(root, word);

            if (result != NULL && result->isEnd) {
                printf("Word found.\n");
            } else {
                printf("Word not found.\n");
            }
        }

        else if (choice == 3) {
            printf("Enter prefix: ");

            if (fgets(word, sizeof(word), stdin) == NULL) {
                break;
            }

            removeNewline(word);

            TrieNode *result = searchPrefix(root, word);

            if (result == NULL) {
                printf("No suggestions found.\n");
            } else {
                int count = 0;
                char suggestion[MAX_WORD];

                strcpy(suggestion, word);

                printf("\nSuggestions:\n");

                suggestWords(
                    result,
                    suggestion,
                    (int)strlen(word),
                    &count
                );

                if (count == 0) {
                    printf("No suggestions found.\n");
                }
            }
        }

        else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
