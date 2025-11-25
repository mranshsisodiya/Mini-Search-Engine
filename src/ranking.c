#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ranking.h"
#include "indexer.h"

// Function to rank documents by frequency (TF)
void rank_documents(const char *word, HashTable *index) {
    WordNode *node = findWord(index, word);  // ✅ Match the actual function name
    if (!node) {
        printf("No results found for '%s'\n", word);
        return;
    }

    RankedDoc docs[100];
    int count = 0;

    DocNode *curr = node->docList;  // ✅ correct field name
    while (curr != NULL) {
        docs[count].doc_id = count;  // optional: assign index if no numeric ID
        docs[count].score = curr->count;  // ✅ use `count` instead of `frequency`
        count++;
        curr = curr->next;
    }

    // Sort by descending score
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (docs[i].score < docs[j].score) {
                RankedDoc temp = docs[i];
                docs[i] = docs[j];
                docs[j] = temp;
            }
        }
    }

    printf("\n🔍 Search results for '%s':\n", word);
    for (int i = 0; i < count; i++) {
        printf("Doc: %s | Score: %.2f\n", node->docList->docName, docs[i].score);
    }
}
