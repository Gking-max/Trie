#include <iostream>
#include <string>
using namespace std;

const int ALPHABET_SIZE = 26;

struct TrieNode {
    TrieNode* children[ALPHABET_SIZE];
    bool isEnd;
    
    TrieNode() {
        isEnd = false;
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            children[i] = nullptr;
        }
    }
};

struct Trie {
    TrieNode* root;

    Trie() {
        root = new TrieNode();
    }
    ~Trie() {
        clear(root);
    }
    void clear(TrieNode* node) {
        if (!node) return;
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            if (node->children[i]) {
                clear(node->children[i]);
            }
        }
        delete node;
    }

    void insert(string word) {
        TrieNode* node = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (!node->children[index]) {
                node->children[index] = new TrieNode();
            }
            node = node->children[index];
        }
        node->isEnd = true;
    }

    bool search(string word) {
        TrieNode* node = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (!node->children[index]) {
                return false;
            }
            node = node->children[index];
        }
        return node->isEnd;
    }

    bool startsWith(string prefix) {
        TrieNode* node = root;
        for (char ch : prefix) {
            int index = ch - 'a';
            if (!node->children[index]) {
                return false;
            }
            node = node->children[index];
        }
        return true;
    }

    bool remove(string word) {
        return deleteWord(root, word, 0);
    }
    
private:
    bool deleteWord(TrieNode* node, string word, int depth) {
        if (!node) return false;
        
        if (depth == word.length()) {
            if (!node->isEnd) return false;
            node->isEnd = false;
            return isEmpty(node);
        }
        
        int index = word[depth] - 'a';
        TrieNode* child = node->children[index];
        
        if (!child) return false;
        
        bool shouldDelete = deleteWord(child, word, depth + 1);
        
        if (shouldDelete) {
            delete child;
            node->children[index] = nullptr;
            return !node->isEnd && isEmpty(node);
        }
        
        return false;
    }
    
    bool isEmpty(TrieNode* node) {
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            if (node->children[i]) return false;
        }
        return true;
    }
};
