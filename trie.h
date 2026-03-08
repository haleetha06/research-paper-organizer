#ifndef TRIE_H
#define TRIE_H

#define ALPHABET_SIZE 26

// Forward declaration of Paper structure
typedef struct Paper Paper;

// Trie Node Structure
typedef struct TrieNode {
    struct TrieNode* children[ALPHABET_SIZE];
    Paper** papers;  // Array of paper pointers
    int paper_count;
    int capacity;
} TrieNode;

// Function Prototypes
TrieNode* createTrieNode(void);
int charToIndex(char c);
int addPaperToTrieNode(TrieNode* node, Paper* paper);
int removePaperFromTrieNode(TrieNode* node, Paper* paper);
int insertIntoTrie(TrieNode* root, const char* text, Paper* paper);
int removeFromTrie(TrieNode* root, const char* text, Paper* paper);
TrieNode* searchInTrie(TrieNode* root, const char* prefix);
void freeTrie(TrieNode* root);

#endif