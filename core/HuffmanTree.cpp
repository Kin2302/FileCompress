#include "HuffmanTree.h"
#include <queue>

HuffmanTree::HuffmanTree(const std::unordered_map<char, int>& freqMap) {
    buildTree(freqMap);
    generateCodes();
}

HuffmanTree::~HuffmanTree() {
    freeTree(root);
}

void HuffmanTree::buildTree(const std::unordered_map<char, int>& freqMap) {
    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, Compare> pq;

    for (const auto& pair : freqMap) {
        pq.push(new HuffmanNode(pair.first, pair.second));
    }

    while (pq.size() > 1) {
        HuffmanNode* left = pq.top(); pq.pop();
        HuffmanNode* right = pq.top(); pq.pop();

        HuffmanNode* merged = new HuffmanNode('\0', left->freq + right->freq, left, right);
        pq.push(merged);
    }

    root = pq.empty() ? nullptr : pq.top();
}

void HuffmanTree::generateCodes() {
    generateCodes(root, "");
}

void HuffmanTree::generateCodes(HuffmanNode* node, const std::string& code) {
    if (!node) return;

    if (!node->left && !node->right) {
        codeTable[node->ch] = code;
    }

    generateCodes(node->left, code + "0");
    generateCodes(node->right, code + "1");
}

void HuffmanTree::freeTree(HuffmanNode* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

const std::map<char, std::string>& HuffmanTree::getCodeTable() const {
    return codeTable;
}

HuffmanNode* HuffmanTree::getRoot() const {
    return root;
}
