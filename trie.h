#ifndef TRIE_H
#define TRIE_H

#include <iostream>
#include <map>
#include <vector>
using namespace std;

class TrieNode {
public:
    map<char, TrieNode*> children;
    bool isEnd;

    TrieNode() {
        isEnd = false;
    }
};

class Trie {
private:
    TrieNode* root;

    void suggestionsHelper(TrieNode* node, string prefix, vector<string>& results) {
        if(node->isEnd)
            results.push_back(prefix);

        for(auto &child : node->children) {
            suggestionsHelper(child.second, prefix + child.first, results);
        }
    }

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(string word) {
        TrieNode* node = root;
        for(char c : word) {
            if(!node->children[c])
                node->children[c] = new TrieNode();

            node = node->children[c];
        }
        node->isEnd = true;
    }

    vector<string> getSuggestions(string prefix) {
        TrieNode* node = root;

        for(char c : prefix) {
            if(!node->children[c])
                return {};
            node = node->children[c];
        }

        vector<string> results;
        suggestionsHelper(node, prefix, results);
        return results;
    }
};

#endif