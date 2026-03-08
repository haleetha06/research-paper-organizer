#include "database.h"
#include "trie.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// Initialize Paper Database
PaperDB* createPaperDB(void) {
    PaperDB* db = (PaperDB*)malloc(sizeof(PaperDB));
    if (!db) return NULL;
    
    db->title_trie = createTrieNode();
    db->author_trie = createTrieNode();
    db->keyword_trie = createTrieNode();
    
    db->count = 0;
    db->capacity = 10;
    db->papers = (Paper**)malloc(db->capacity * sizeof(Paper*));
    
    if (!db->title_trie || !db->author_trie || !db->keyword_trie || !db->papers) {
        if (db->title_trie) freeTrie(db->title_trie);
        if (db->author_trie) freeTrie(db->author_trie);
        if (db->keyword_trie) freeTrie(db->keyword_trie);
        if (db->papers) free(db->papers);
        free(db);
        return NULL;
    }
    
    return db;
}

// Create a new paper
Paper* createPaper(const char* title, char authors[][MAX_AUTHOR_LENGTH], int author_count, 
                   int year, char keywords[][MAX_KEYWORD_LENGTH], int keyword_count) {
    Paper* paper = (Paper*)malloc(sizeof(Paper));
    if (!paper) return NULL;
    
    strncpy(paper->title, title, MAX_TITLE_LENGTH - 1);
    paper->title[MAX_TITLE_LENGTH - 1] = '\0';
    
    paper->author_count = (author_count > MAX_AUTHORS) ? MAX_AUTHORS : author_count;
    for (int i = 0; i < paper->author_count; i++) {
        strncpy(paper->authors[i], authors[i], MAX_AUTHOR_LENGTH - 1);
        paper->authors[i][MAX_AUTHOR_LENGTH - 1] = '\0';
    }
    
    paper->year = year;
    
    paper->keyword_count = (keyword_count > MAX_KEYWORDS) ? MAX_KEYWORDS : keyword_count;
    for (int i = 0; i < paper->keyword_count; i++) {
        strncpy(paper->keywords[i], keywords[i], MAX_KEYWORD_LENGTH - 1);
        paper->keywords[i][MAX_KEYWORD_LENGTH - 1] = '\0';
    }
    
    paper->next = NULL;
    return paper;
}

// Add paper to database
int addPaperToDB(PaperDB* db, Paper* paper) {
    if (!db || !paper) return 0;
    
    if (db->count == db->capacity) {
        int new_capacity = db->capacity * 2;
        Paper** new_papers = (Paper**)realloc(db->papers, new_capacity * sizeof(Paper*));
        if (!new_papers) return 0;
        
        db->papers = new_papers;
        db->capacity = new_capacity;
    }
    db->papers[db->count++] = paper;
    
    if (!insertIntoTrie(db->title_trie, paper->title, paper)) return 0;
    
    for (int i = 0; i < paper->author_count; i++) {
        if (!insertIntoTrie(db->author_trie, paper->authors[i], paper)) return 0;
    }
    
    for (int i = 0; i < paper->keyword_count; i++) {
        if (!insertIntoTrie(db->keyword_trie, paper->keywords[i], paper)) return 0;
    }
    
    return 1;
}

// Remove paper from database
int removePaperFromDB(PaperDB* db, int index) {
    if (!db || index < 0 || index >= db->count) return 0;
    
    Paper* paper_to_remove = db->papers[index];
    
    removeFromTrie(db->title_trie, paper_to_remove->title, paper_to_remove);
    
    for (int i = 0; i < paper_to_remove->author_count; i++) {
        removeFromTrie(db->author_trie, paper_to_remove->authors[i], paper_to_remove);
    }
    
    for (int i = 0; i < paper_to_remove->keyword_count; i++) {
        removeFromTrie(db->keyword_trie, paper_to_remove->keywords[i], paper_to_remove);
    }
    
    free(paper_to_remove);
    
    for (int i = index; i < db->count - 1; i++) {
        db->papers[i] = db->papers[i + 1];
    }
    
    db->count--;
    return 1;
}

// Remove duplicates from search results
void removeDuplicates(Paper** papers, int* count) {
    if (*count <= 1) return;
    
    int new_count = 0;
    for (int i = 0; i < *count; i++) {
        int is_duplicate = 0;
        for (int j = 0; j < new_count; j++) {
            if (papers[i] == papers[j]) {
                is_duplicate = 1;
                break;
            }
        }
        if (!is_duplicate) {
            papers[new_count++] = papers[i];
        }
    }
    
    *count = new_count;
}

// Search papers by title prefix
Paper** searchByTitle(PaperDB* db, const char* prefix, int* count) {
    TrieNode* node = searchInTrie(db->title_trie, prefix);
    if (!node) {
        *count = 0;
        return NULL;
    }
    
    *count = node->paper_count;
    removeDuplicates(node->papers, count);
    return node->papers;
}

// Search papers by author prefix
Paper** searchByAuthor(PaperDB* db, const char* prefix, int* count) {
    TrieNode* node = searchInTrie(db->author_trie, prefix);
    if (!node) {
        *count = 0;
        return NULL;
    }
    
    *count = node->paper_count;
    removeDuplicates(node->papers, count);
    return node->papers;
}

// Search papers by keyword prefix
Paper** searchByKeyword(PaperDB* db, const char* prefix, int* count) {
    TrieNode* node = searchInTrie(db->keyword_trie, prefix);
    if (!node) {
        *count = 0;
        return NULL;
    }
    
    *count = node->paper_count;
    removeDuplicates(node->papers, count);
    return node->papers;
}

// Search papers by year
Paper** searchByYear(PaperDB* db, int year, int* count) {
    Paper** results = (Paper**)malloc(db->count * sizeof(Paper*));
    if (!results) {
        *count = 0;
        return NULL;
    }
    
    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (db->papers[i]->year == year) {
            results[found++] = db->papers[i];
        }
    }
    
    *count = found;
    return results;
}

// Free paper database
void freePaperDB(PaperDB* db) {
    if (!db) return;
    
    freeTrie(db->title_trie);
    freeTrie(db->author_trie);
    freeTrie(db->keyword_trie);
    
    for (int i = 0; i < db->count; i++) {
        free(db->papers[i]);
    }
    
    free(db->papers);
    free(db);
}