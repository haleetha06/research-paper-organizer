#include "file_handler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Save database to file
int saveToFile(PaperDB* db, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) return 0;
    
    fwrite(&db->count, sizeof(int), 1, file);
    
    for (int i = 0; i < db->count; i++) {
        Paper* paper = db->papers[i];
        
        int title_len = strlen(paper->title) + 1;
        fwrite(&title_len, sizeof(int), 1, file);
        fwrite(paper->title, sizeof(char), title_len, file);
        
        fwrite(&paper->author_count, sizeof(int), 1, file);
        for (int j = 0; j < paper->author_count; j++) {
            int author_len = strlen(paper->authors[j]) + 1;
            fwrite(&author_len, sizeof(int), 1, file);
            fwrite(paper->authors[j], sizeof(char), author_len, file);
        }
        
        fwrite(&paper->year, sizeof(int), 1, file);
        
        fwrite(&paper->keyword_count, sizeof(int), 1, file);
        for (int j = 0; j < paper->keyword_count; j++) {
            int keyword_len = strlen(paper->keywords[j]) + 1;
            fwrite(&keyword_len, sizeof(int), 1, file);
            fwrite(paper->keywords[j], sizeof(char), keyword_len, file);
        }
    }
    
    fclose(file);
    return 1;
}

// Load database from file
PaperDB* loadFromFile(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) return NULL;
    
    PaperDB* db = createPaperDB();
    if (!db) {
        fclose(file);
        return NULL;
    }
    
    int count;
    if (fread(&count, sizeof(int), 1, file) != 1) {
        fclose(file);
        freePaperDB(db);
        return NULL;
    }
    
    for (int i = 0; i < count; i++) {
        int title_len;
        if (fread(&title_len, sizeof(int), 1, file) != 1) break;
        char title[title_len];
        if (fread(title, sizeof(char), title_len, file) != title_len) break;
        
        int author_count;
        if (fread(&author_count, sizeof(int), 1, file) != 1) break;
        char authors[author_count][MAX_AUTHOR_LENGTH];
        
        for (int j = 0; j < author_count; j++) {
            int author_len;
            if (fread(&author_len, sizeof(int), 1, file) != 1) break;
            char author[author_len];
            if (fread(author, sizeof(char), author_len, file) != author_len) break;
            strncpy(authors[j], author, MAX_AUTHOR_LENGTH - 1);
            authors[j][MAX_AUTHOR_LENGTH - 1] = '\0';
        }
        
        int year;
        if (fread(&year, sizeof(int), 1, file) != 1) break;
        
        int keyword_count;
        if (fread(&keyword_count, sizeof(int), 1, file) != 1) break;
        char keywords[keyword_count][MAX_KEYWORD_LENGTH];
        
        for (int j = 0; j < keyword_count; j++) {
            int keyword_len;
            if (fread(&keyword_len, sizeof(int), 1, file) != 1) break;
            char keyword[keyword_len];
            if (fread(keyword, sizeof(char), keyword_len, file) != keyword_len) break;
            strncpy(keywords[j], keyword, MAX_KEYWORD_LENGTH - 1);
            keywords[j][MAX_KEYWORD_LENGTH - 1] = '\0';
        }
        
        Paper* paper = createPaper(title, authors, author_count, year, keywords, keyword_count);
        if (paper) {
            addPaperToDB(db, paper);
        }
    }
    
    fclose(file);
    return db;
}