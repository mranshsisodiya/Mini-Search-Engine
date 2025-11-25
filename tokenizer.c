#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

// Function to clean a word: convert to lowercase and remove punctuation
void clean_word(char *word) {
    int i, j = 0;
    for (i = 0; word[i]; i++) {
        if (isalpha(word[i])) { // keep only letters
            word[j++] = tolower(word[i]);
        }
    }
    word[j] = '\0'; // null terminate
}

// Function to tokenize and print words from a file
void tokenize_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    char line[1000];
    char word[MAX_WORD_LEN];

    printf("\nTokens from %s:\n", filename);

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            strcpy(word, token);
            clean_word(word);
            if (strlen(word) > 0) {
                printf("%s\n", word);
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

int main() {
    char folder_path[] = "C:\\Users\\mrans\\Desktop\\mini_search_engine\\docs\\";
    char *files[] = {"doc1.txt", "doc2.txt"};
    int num_files = 2;

    for (int i = 0; i < num_files; i++) {
        char path[200];
        snprintf(path, sizeof(path), "%s%s", folder_path, files[i]);
        tokenize_file(path);
    }

    return 0;
}
