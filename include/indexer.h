// indexer.h
#ifndef INDEXER_H
#define INDEXER_H

#define TABLE_SIZE 20000
#define MAX_WORD_LEN 100

typedef struct DocNode {
    char docName[100];
    int count;
    struct DocNode *next;
} DocNode;

typedef struct WordNode {
    char word[MAX_WORD_LEN];
    DocNode *docList;
    struct WordNode *next;
} WordNode;

typedef struct HashTable {
    WordNode *table[TABLE_SIZE];
} HashTable;

unsigned int hash(const char *str);
HashTable *createTable();
void insertWord(HashTable *ht, const char *word, const char *docName);
void displayIndex(HashTable *ht);
void clean_word(char *word);
WordNode* findWord(HashTable *ht, const char *word);
#endif