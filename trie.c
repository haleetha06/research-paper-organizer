#include "trie.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

// Create a new Trie node
TrieNode* createTrieNode(void) {
    TrieNode* node = (TrieNode*)malloc(sizeof(TrieNode));
    if (!node) return NULL;
    
    for (int i = 0; i < ALPHABET_SIZE; i++)
        node->children[i] = NULL;
    
    node->paper_count = 0;
    node->capacity = 2;
    node->papers = (Paper**)malloc(node->capacity * sizeof(Paper*));
    if (!node->papers) {
        free(node);
        return NULL;
    }
    
    return node;
}

// Convert char to index (case-insensitive)
int charToIndex(char c) {
    if (isalpha(c)) {
        return tolower(c) - 'a';
    }
    return -1; // for invalid character
}

// Add paper reference to the trie node
int addPaperToTrieNode(TrieNode* node, Paper* paper) {
    if (node->paper_count == node->capacity) {
        int new_capacity = node->capacity * 2;
        Paper** new_papers = (Paper**)realloc(node->papers, new_capacity * sizeof(Paper*));
        if (!new_papers) return 0;
        
        node->papers = new_papers;
        node->capacity = new_capacity;
    }
    
    // Check if paper already exists in this node
    for (int i = 0; i < node->paper_count; i++) {
        if (node->papers[i] == paper) {
            return 1; // if paper already exists
        }
    }
    
    node->papers[node->paper_count++] = paper;
    return 1;
}

// Remove paper reference from trie node
int removePaperFromTrieNode(TrieNode* node, Paper* paper) {
    int found_index = -1;
    
    for (int i = 0; i < node->paper_count; i++) {
        if (node->papers[i] == paper) {
            found_index = i;
            break;
        }
    }
    
    if (found_index == -1) return 0;
    
    for (int i = found_index; i < node->paper_count - 1; i++) {
        node->papers[i] = node->papers[i + 1];
    }
    
    node->paper_count--;
    return 1;
}

// Insert paper into Trie
int insertIntoTrie(TrieNode* root, const char* text, Paper* paper) {
    TrieNode* crawler = root;
    
    for (int i = 0; text[i] != '\0'; i++) {
        int index = charToIndex(text[i]);
        if (index == -1) continue;
        
        if (!crawler->children[index]) {
            crawler->children[index] = createTrieNode();
            if (!crawler->children[index]) return 0;
        }
        crawler = crawler->children[index];
        
        if (!addPaperToTrieNode(crawler, paper)) return 0;
    }
    
    return 1;
}

// Remove paper from Trie
int removeFromTrie(TrieNode* root, const char* text, Paper* paper) {
    TrieNode* crawler = root;
    
    for (int i = 0; text[i] != '\0'; i++) {
        int index = charToIndex(text[i]);
        if (index == -1) continue;
        
        if (!crawler->children[index]) {
            return 0;
        }
        crawler = crawler->children[index];
        
        removePaperFromTrieNode(crawler, paper);
    }
    
    return 1;
}

// Search in trie
TrieNode* searchInTrie(TrieNode* root, const char* prefix) {
    TrieNode* crawler = root;
    
    for (int i = 0; prefix[i] != '\0'; i++) {
        int index = charToIndex(prefix[i]);
        if (index == -1) continue;
        
        if (!crawler->children[index]) {
            return NULL;
        }
        crawler = crawler->children[index];
    }
    
    return crawler;
}

// Free trie memory recursively
void freeTrie(TrieNode* root) {
    if (!root) return;
    
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        freeTrie(root->children[i]);
    }
    
    free(root->papers);
    free(root);
}