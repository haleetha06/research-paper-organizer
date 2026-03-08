#ifndef DATABASE_H
#define DATABASE_H

#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_KEYWORD_LENGTH 30
#define MAX_KEYWORDS 5
#define MAX_AUTHORS 5

// Forward declaration of TrieNode
typedef struct TrieNode TrieNode;

// Paper Structure
typedef struct Paper {
    char title[MAX_TITLE_LENGTH];
    char authors[MAX_AUTHORS][MAX_AUTHOR_LENGTH];
    int year;
    char keywords[MAX_KEYWORDS][MAX_KEYWORD_LENGTH];
    int author_count;
    int keyword_count;
    struct Paper* next;
} Paper;

// Paper Database Structure
typedef struct {
    TrieNode* title_trie;
    TrieNode* author_trie;
    TrieNode* keyword_trie;
    Paper** papers;
    int count;
    int capacity;
} PaperDB;

// Function Prototypes
PaperDB* createPaperDB(void);
Paper* createPaper(const char* title, char authors[][MAX_AUTHOR_LENGTH], int author_count, 
                   int year, char keywords[][MAX_KEYWORD_LENGTH], int keyword_count);
int addPaperToDB(PaperDB* db, Paper* paper);
int removePaperFromDB(PaperDB* db, int index);
Paper** searchByTitle(PaperDB* db, const char* prefix, int* count);
Paper** searchByAuthor(PaperDB* db, const char* prefix, int* count);
Paper** searchByKeyword(PaperDB* db, const char* prefix, int* count);
Paper** searchByYear(PaperDB* db, int year, int* count);
void removeDuplicates(Paper** papers, int* count);
void freePaperDB(PaperDB* db);

#endif