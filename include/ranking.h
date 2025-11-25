#ifndef RANKING_H
#define RANKING_H
#include "indexer.h"
// Forward declaration avoids circular dependency
typedef struct InvertedIndex InvertedIndex;

typedef struct {
    int doc_id;
    float score;
} RankedDoc;

void rank_documents(const char *word, HashTable *index);
float compute_tf_idf(const char *word, int doc_id, HashTable *index);

#endif