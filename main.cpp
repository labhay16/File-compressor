#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
#include<queue>
#include<unordered_map>
#include<fstream>

using namespace std;

struct Node{
    unsigned char ch;
    unsigned long long freq;
    Node* left;
    Node* right;
    Node(unsigned char c, unsigned long long f, Node* l = nullptr, Node* r = nullptr)
        : ch(c), freq(f), left(l), right(r) {}
};

struct Compare{
    bool operator()(Node* a, Node* b){
        if(a->freq != b->freq) return a->freq > b->freq;
        return a->ch > b->ch;
    }
};

void freetree(Node* root){
    if(root == nullptr) return;
    freetree(root->left);
    freetree(root->right);
    delete root;
}

Node* buildHuffmanTree(const std::unordered_map<unsigned char, unsigned long long>& freqMap){
    std::priority_queue<Node*, std::vector<Node*>, Compare> pq;
    for(const auto& pair : freqMap){
        pq.push(new Node(pair.first, pair.second));
    }
    while(pq.size() > 1){
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* parent = new Node('\0', left->freq + right->freq, left, right);
        pq.push(parent);
    }
    return pq.top();
}

void generateCodes(Node* root, const std::string& code, std::unordered_map<unsigned char, std::string>& codes){
    if(root == nullptr) return;
    if(!root->left && !root->right){
        codes[root->ch] = code;
    }
    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

bool compressfile(const string& inputFile, const string& outputFile){
    ifstream in(inputFile, ios::binary);
    if(!in) return false;

    unordered_map<unsigned char, unsigned long long> freqMap;
    unsigned long long totalChars = 0;
    unsigned char ch;
    while(in.read(reinterpret_cast<char*>(&ch), sizeof(ch))){
        freqMap[ch]++;
        totalChars++;
    }
    in.clear();
    in.seekg(0);

    Node* root = buildHuffmanTree(freqMap);
    unordered_map<unsigned char, string> codes;
    generateCodes(root, "", codes);

    ofstream out(outputFile, ios::binary);
    if(!out) return false;

    unsigned long long mapSize = freqMap.size();
    out.write(reinterpret_cast<const char*>(&totalChars), sizeof(totalChars));
    out.write(reinterpret_cast<const char*>(&mapSize), sizeof(mapSize));

    for(const auto& pair : freqMap){
        out.write(reinterpret_cast<const char*>(&pair.first), sizeof(pair.first));
        out.write(reinterpret_cast<const char*>(&pair.second), sizeof(pair.second));
    }

    string buffer;
    while(in.read(reinterpret_cast<char*>(&ch), sizeof(ch))){
        buffer += codes[ch];
        while(buffer.size() >= 8){
            unsigned char byte = 0;
            for(int i = 0; i < 8; ++i){
                byte <<= 1;
                if(buffer[i] == '1') byte |= 1;
            }
            out.write(reinterpret_cast<const char*>(&byte), sizeof(byte));
            buffer.erase(0, 8);
        }
    }

    if(!buffer.empty()){
        unsigned char byte = 0;
        for(size_t i = 0; i < buffer.size(); ++i){
            byte <<= 1;
            if(buffer[i] == '1') byte |= 1;
        }
        byte <<= (8 - buffer.size());
        out.write(reinterpret_cast<const char*>(&byte), sizeof(byte));
    }

    freetree(root);
    return true;
}

bool decompressfile(const std::string& inputFile, const std::string& outputFile){
    std::ifstream in(inputFile, std::ios::binary);
    if(!in) return false;

    unsigned long long totalChars = 0;
    unsigned long long mapSize = 0;
    in.read(reinterpret_cast<char*>(&totalChars), sizeof(totalChars));
    in.read(reinterpret_cast<char*>(&mapSize), sizeof(mapSize));

    std::unordered_map<unsigned char, unsigned long long> freqMap;
    for(unsigned long long i = 0; i < mapSize; ++i){
        unsigned char ch;
        unsigned long long freq;
        in.read(reinterpret_cast<char*>(&ch), sizeof(ch));
        in.read(reinterpret_cast<char*>(&freq), sizeof(freq));
        freqMap[ch] = freq;
    }

    Node* root = buildHuffmanTree(freqMap);

    std::ofstream out(outputFile, std::ios::binary);
    if(!out) return false;

    Node* current = root;
    unsigned long long written = 0;
    unsigned char byte;
    while(written < totalChars && in.read(reinterpret_cast<char*>(&byte), sizeof(byte))){
        for(int i = 7; i >= 0 && written < totalChars; --i){
            bool bit = (byte >> i) & 1;
            current = bit ? current->right : current->left;
            if(!current->left && !current->right){
                out.write(reinterpret_cast<const char*>(&current->ch), sizeof(current->ch));
                written++;
                current = root;
            }
        }
    }

    freetree(root);
    return true;
}

int main(){
    int choice;
    std::string inputPath, outputPath;

    cout << "=== Huffman File Compressor (C++) ===\n";
    cout << "1. Compress a file\n";
    cout << "2. Decompress a file\n";
    cout << "Enter choice (1 or 2): ";
    cin >> choice;

    cout << "Enter input file path: ";
    cin >> inputPath;
    cout << "Enter output file path: ";
    cin >> outputPath;

    if (choice == 1) {
        compressfile(inputPath, outputPath);
    } else if (choice == 2) {
        decompressfile(inputPath, outputPath);
    } else {
        cout << "Invalid choice.\n";
    }

    return 0;
}
