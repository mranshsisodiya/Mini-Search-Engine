#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "indexer.h"
#include <dirent.h>

void trim(char *str);
void searchMultiple(HashTable *ht, const char *query);
void searchMultipleToBuffer(HashTable *ht, const char *query, char *outBuf, int maxLen);

int main(int argc, char **argv) {
    HashTable *ht = createTable();
    char folder[256] = "./docs/";
    FILE *file;
    DIR *dir;
    struct dirent *ent;

    // Build index once
    if ((dir = opendir(folder)) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            if (strstr(ent->d_name, ".txt")) {
                char path[256];
                snprintf(path, sizeof(path), "%s%s", folder, ent->d_name);
                file = fopen(path, "r");
                if (!file) continue;

                char line[1024], word[MAX_WORD_LEN];
                while (fgets(line, sizeof(line), file)) {
                    char *token = strtok(line, " \t\n");
                    while (token) {
                        strcpy(word, token);
                        clean_word(word);
                        if (strlen(word) > 0)
                            insertWord(ht, word, ent->d_name);
                        token = strtok(NULL, " \t\n");
                    }
                }
                fclose(file);
            }
        }
        closedir(dir);
    } else {
        printf("Error: Could not open docs folder.\n");
        return 1;
    }

    // --- Batch mode ---
    if (argc == 3) {
        FILE *qf = fopen(argv[1], "r");
        FILE *rf = fopen(argv[2], "w");
        if (!qf) { printf("Cannot open queries file %s\n", argv[1]); return 1; }
        if (!rf) { printf("Cannot write results file %s\n", argv[2]); return 1; }

        fprintf(rf, "qid,retrieved\n");
        char buf[1024];
        while (fgets(buf, sizeof(buf), qf)) {
            buf[strcspn(buf, "\r\n")] = 0;
            if (strlen(buf) == 0) continue;
            char *tab = strchr(buf, '\t');
            if (!tab) continue;
            *tab = '\0';
            char *qid = buf;
            char *query = tab + 1;
            trim(query);

            char outBuf[4096] = {0};
            searchMultipleToBuffer(ht, query, outBuf, sizeof(outBuf));
            fprintf(rf, "%s,\"%s\"\n", qid, outBuf);
        }
        fclose(qf);
        fclose(rf);
        printf("✅ Wrote results to %s\n", argv[2]);
        return 0;
    }

    // --- Interactive mode ---
    printf("Mini Search Engine Ready!\n");
    printf("Type your query (multiple words allowed) or 'exit' to quit.\n");

    char query[256];
    while (1) {
        printf("\nSearch: ");
        fgets(query, sizeof(query), stdin);
        query[strcspn(query, "\r\n")] = 0;
        trim(query);
        if (strcmp(query, "exit") == 0)
            break;
        searchMultiple(ht, query);
    }
    return 0;
}
