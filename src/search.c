#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "indexer.h"
#include "ranking.h"

typedef struct {
    char docName[100];
    int count;
} DocFrequency;

// Trim spaces
void trim(char *str) {
    int start = 0;
    while (isspace((unsigned char)str[start])) start++;
    int end = strlen(str) - 1;
    while (end >= 0 && isspace((unsigned char)str[end])) end--;
    memmove(str, str + start, end - start + 1);
    str[end - start + 1] = '\0';
}

// Find or add doc
int findOrAddDoc(DocFrequency docs[], int *size, const char *docName) {
    for (int i = 0; i < *size; i++)
        if (strcmp(docs[i].docName, docName) == 0) return i;
    strcpy(docs[*size].docName, docName);
    docs[*size].count = 0;
    (*size)++;
    return (*size - 1);
}

// Show preview snippet from doc (matches any query word)
// Show preview snippet from doc (matches any query word)
void showSnippet(const char *filename, const char *query) {
    char fullPath[300];
    snprintf(fullPath, sizeof(fullPath), "./docs/%s", filename);
    FILE *f = fopen(fullPath, "r");
    if (!f) return;

    char buffer[2048];
    char queryCopy[256];
    strcpy(queryCopy, query);

    // Convert query to lowercase once
    for (int i = 0; queryCopy[i]; i++)
        queryCopy[i] = tolower(queryCopy[i]);

    int snippetShown = 0;
    while (fgets(buffer, sizeof(buffer), f)) {
        // Create lowercase version of the buffer
        char lineLower[2048];
        strcpy(lineLower, buffer);
        for (int i = 0; lineLower[i]; i++)
            lineLower[i] = tolower(lineLower[i]);

        // Make a fresh copy of query each time
        char tempQuery[256];
        strcpy(tempQuery, queryCopy);

        char *word = strtok(tempQuery, " \t\n");
        while (word) {
            if (strstr(lineLower, word)) {
                // Clean extra spaces and print safe snippet
                buffer[strcspn(buffer, "\r\n")] = 0; // remove newline
                trim(buffer);
                if (strlen(buffer) > 0)
                    printf("   -> %.200s\n", buffer); // truncate long line safely
                else
                    printf("   -> [Text too long or empty line]\n");
                snippetShown = 1;
                break;
            }
            word = strtok(NULL, " \t\n");
        }
        if (snippetShown) break;
    }

    if (!snippetShown)
        printf("   -> [No visible match found]\n");

    fclose(f);
}


// Multi-word search
void searchMultiple(HashTable *ht, const char *query) {
    char queryCopy[256];
    strcpy(queryCopy, query);
    trim(queryCopy);

    // Split the query into individual words
    char *word = strtok(queryCopy, " \t\n");
    DocFrequency docs[10000];
    int docCount = 0;

    while (word) {
        // Clean each query word (remove punctuation and lowercase)
        char cleanWord[MAX_WORD_LEN];
        int j = 0;
        for (int i = 0; word[i]; i++)
            if (isalpha(word[i])) cleanWord[j++] = tolower(word[i]);
        cleanWord[j] = '\0';

        // Find matching word in hash table
        unsigned int index = hash(cleanWord);
        WordNode *entry = ht->table[index];
        while (entry) {
            if (strcmp(entry->word, cleanWord) == 0) {
                // Add or update document frequency count
                DocNode *d = entry->docList;
                while (d) {
                    int pos = findOrAddDoc(docs, &docCount, d->docName);
                    docs[pos].count++;
                    d = d->next;
                }
                break;
            }
            entry = entry->next;
        }
        word = strtok(NULL, " \t\n");
    }

    // No matching documents
    if (docCount == 0) {
        printf("\nNo results for '%s'\n", query);
        return;
    }

    // Sort results by number of word matches (descending)
    for (int i = 0; i < docCount - 1; i++)
        for (int j = i + 1; j < docCount; j++)
            if (docs[j].count > docs[i].count) {
                DocFrequency temp = docs[i];
                docs[i] = docs[j];
                docs[j] = temp;
            }

    // Display ranked results
    printf("\nResults for '%s':\n", query);
    printf("----------------------------\n");
    for (int i = 0; i < docCount; i++) {
        printf("%d. %s (%d matches)\n", i + 1, docs[i].docName, docs[i].count);
        showSnippet(docs[i].docName, query); // print snippet from doc
    }
}

// fill outBuf with top-K doc names separated by spaces (no suffix path)
void searchMultipleToBuffer(HashTable *ht, const char *query, char *outBuf, int maxLen) {
    // We copy the logic of searchMultiple but fill a buffer
    char queryCopy[256];
    strcpy(queryCopy, query);
    trim(queryCopy);

    char *word = strtok(queryCopy, " \t\n");
    typedef struct { char name[100]; int count; } DF;
    DF docs[2000];
    int docCount = 0;

    while (word) {
        char cleanWord[MAX_WORD_LEN];
        int j = 0;
        for (int i = 0; word[i]; i++)
            if (isalpha(word[i])) cleanWord[j++] = tolower(word[i]);
        cleanWord[j] = '\0';
        if (strlen(cleanWord)==0) { word = strtok(NULL," \t\n"); continue; }

        unsigned int index = hash(cleanWord);
        WordNode *entry = ht->table[index];
        while (entry) {
            if (strcmp(entry->word, cleanWord) == 0) {
                DocNode *d = entry->docList;
                while (d) {
                    // find or add
                    int pos = -1;
                    for (int x=0;x<docCount;x++) if (strcmp(docs[x].name, d->docName)==0) { pos=x; break; }
                    if (pos==-1) { strcpy(docs[docCount].name,d->docName); docs[docCount].count=0; pos=docCount++; }
                    docs[pos].count++;
                    d = d->next;
                }
                break;
            }
            entry = entry->next;
        }
        word = strtok(NULL, " \t\n");
    }

    if (docCount==0) { outBuf[0]=0; return; }
    // sort descending
    for (int i=0;i<docCount-1;i++) for (int j=i+1;j<docCount;j++)
        if (docs[j].count>docs[i].count) {
            DF tmp = docs[i]; docs[i]=docs[j]; docs[j]=tmp;
        }

    // join top-K into outBuf
    int written = 0;
    int K = 10;
    for (int i=0;i<docCount && i<K;i++) {
        int add = snprintf(outBuf+written, maxLen-written, "%s%s", (i?" ":""), docs[i].name);
        if (add < 0 || written+add >= maxLen) break;
        written += add;
    }
}
void search_word(const char *word, HashTable *index) {
    rank_documents(word, index);
}