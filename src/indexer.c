#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include "../include/indexer.h"

// Hash function
unsigned int hash(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + tolower(c); // hash * 33 + c
    return hash % TABLE_SIZE;
}

// Create hash table
HashTable *createTable() {
    HashTable *ht = (HashTable *)malloc(sizeof(HashTable));
    for (int i = 0; i < TABLE_SIZE; i++)
        ht->table[i] = NULL;
    return ht;
}

// Add doc to a word’s list (avoid duplicates)
void addDoc(DocNode **head, const char *docName) {
    DocNode *temp = *head;
    while (temp) {
        if (strcmp(temp->docName, docName) == 0)
            return; // already present
        temp = temp->next;
    }

    DocNode *newNode = (DocNode *)malloc(sizeof(DocNode));
    strcpy(newNode->docName, docName);
    newNode->next = *head;
    *head = newNode;
}

// Insert word into hash table
void insertWord(HashTable *ht, const char *word, const char *docName) {
    if (!word || !docName || strlen(word) == 0)
        return;

    unsigned int index = hash(word);
    WordNode *entry = ht->table[index];

    // Traverse linked list at this bucket
    while (entry) {
        if (strcmp(entry->word, word) == 0) {
            addDoc(&entry->docList, docName);
            return;
        }
        entry = entry->next;
    }

    // Word not found → create new word node
    WordNode *newWord = (WordNode *)malloc(sizeof(WordNode));
    if (!newWord) {
        fprintf(stderr, "Memory allocation failed for word '%s'\n", word);
        exit(1);
    }

    strcpy(newWord->word, word);
    newWord->docList = NULL;
    newWord->next = ht->table[index];
    ht->table[index] = newWord;

    addDoc(&newWord->docList, docName);
}


// Display full inverted index
void displayIndex(HashTable *ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        WordNode *entry = ht->table[i];
        while (entry) {
            printf("%s -> ", entry->word);
            DocNode *d = entry->docList;
            while (d) {
                printf("%s ", d->docName);
                d = d->next;
            }
            printf("\n");
            entry = entry->next;
        }
    }
}

// Helper to clean a word
void clean_word(char *word) {
    int i, j = 0;
    for (i = 0; word[i]; i++) {
        if (isalpha(word[i]))
            word[j++] = tolower(word[i]);
    }
    word[j] = '\0';
}
void freeTable(HashTable *ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        WordNode *entry = ht->table[i];
        while (entry) {
            DocNode *doc = entry->docList;
            while (doc) {
                DocNode *tmpD = doc;
                doc = doc->next;
                free(tmpD);
            }
            WordNode *tmpW = entry;
            entry = entry->next;
            free(tmpW);
        }
    }
    free(ht);
}
WordNode* findWord(HashTable *ht, const char *word) {
    unsigned int index = hash(word);
    WordNode *entry = ht->table[index];
    while (entry) {
        if (strcmp(entry->word, word) == 0)
            return entry;
        entry = entry->next;
    }
    return NULL;
}
// Build index from all .txt files in docs folder
// int main() {
//     DIR *dir;
//     struct dirent *ent;
//     char folder[] = "./docs/";
//     HashTable *index = createTable();
//
//     if ((dir = opendir(folder)) != NULL) {
//         while ((ent = readdir(dir)) != NULL) {
//             if (strstr(ent->d_name, ".txt")) {
//                 char path[256];
//                 snprintf(path, sizeof(path), "%s%s", folder, ent->d_name);
//                 FILE *file = fopen(path, "r");
//                 if (!file) {
//                     printf("Error opening %s\n", path);
//                     continue;
//                 }
//
//                 char line[1024];
//                 char word[MAX_WORD_LEN];
//                 while (fgets(line, sizeof(line), file)) {
//                     char *token = strtok(line, " \t\n");
//                     while (token) {
//                         strcpy(word, token);
//                         clean_word(word);
//                         if (strlen(word) > 0)
//                             insertWord(index, word, ent->d_name);
//                         token = strtok(NULL, " \t\n");
//                     }
//                 }
//                 fclose(file);
//             }
//         }
//         closedir(dir);
//     } else {
//         perror("Could not open docs folder");
//         return 1;
//     }
//
//     printf("\n=== Inverted Index ===\n");
//     displayIndex(index);
//     return 0;
// }
