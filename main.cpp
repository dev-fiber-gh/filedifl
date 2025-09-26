/*
    filedifl is a C++ program that compares two files line by line and displays the changes (unchanged, removed, added) with different colors.
*/
#include <list>
#include <vector>
#include <cstdint>
#include <iostream>
#include <unordered_map>

#include <memory.h>


uint64_t hash_i(const uint64_t* const data) {
    return *data;
}
uint64_t hash(const uint64_t* const data, uint64_t pr_hash) {
    return *data;
}
uint64_t hash_2_i(const uint64_t* const data) {
    uint64_t hash = 0;
    for(int i = 0; i < 2; i++) hash = (hash << 32) + data[i];
    return hash;
}
uint64_t hash_2(const uint64_t* const data, uint64_t pr_hash) {
    pr_hash = (pr_hash << 32) + data[1];
    return pr_hash;
}
uint64_t hash_4_i(const uint64_t* const data) {
    uint64_t hash = 0;
    for(int i = 0; i < 4; i++) hash = (hash << 16) + data[i];
    return hash;
}
uint64_t hash_4(const uint64_t* const data, uint64_t pr_hash) {
    pr_hash = (pr_hash << 16) + data[3];
    return pr_hash;
}
uint64_t hash_8_i(const uint64_t* const data) {
    uint64_t hash = 0;
    for(int i = 0; i < 8; i++) hash = (hash << 8) + data[i];
    return hash;
}
uint64_t hash_8(const uint64_t* const data, uint64_t pr_hash) {
    pr_hash = (pr_hash << 8) + data[7];
    return pr_hash;
}
uint64_t hash_16_i(const uint64_t* const data) {
    uint64_t hash = 0;
    for(int i = 0; i < 16; i++) hash = (hash << 4) + data[i];
    return hash;
}
uint64_t hash_16(const uint64_t* const data, uint64_t pr_hash) {
    pr_hash = (pr_hash << 4) + data[15];
    return pr_hash;
}
uint64_t hash_32_i(const uint64_t* const data) {
    uint64_t hash = 0;
    for(int i = 0; i < 32; i++) hash = (hash << 2) + data[i];
    return hash;
}
uint64_t hash_32(const uint64_t* const data, uint64_t pr_hash) {
    pr_hash = (pr_hash << 2) + data[31];
    return pr_hash;
}
uint64_t hash_64_i(const uint64_t* const data) {
    uint64_t hash = 0;
    for(int i = 0; i < 64; i++) hash = (hash << 1) + data[i];
    return hash;
}
uint64_t hash_64(const uint64_t* const data, uint64_t pr_hash) {
    pr_hash = (pr_hash << 1) + data[63];
    return pr_hash;
}


#define MakeHash64(Size)\
uint64_t hash_##Size##_i(const uint64_t* const data) {\
    uint64_t hash = 0;\
    for(int i = 0; i < 64; i++) {\
        uint32_t summ = 0;\
        for(uint32_t j = 0; j < (Size) >> 6; j++) summ += data[i + j*64];\
        hash = (hash << 1) + summ;\
    }\
    return hash;\
}\
uint64_t hash_##Size(const uint64_t* const data, uint64_t pr_hash) {\
    uint32_t summ = 0;\
    for(uint32_t j = 0; j < (Size) >> 6; j++) summ += data[63 + j*64];\
    pr_hash = (pr_hash << 1) + summ;\
    return pr_hash;\
}

MakeHash64(128);
MakeHash64(256);
MakeHash64(512);


typedef uint64_t (*function_i)(const uint64_t* const);
typedef uint64_t (*function)(const uint64_t* const, uint64_t);
function_i func_i[10] = { 
    hash_512_i, hash_256_i, hash_128_i, hash_64_i, hash_32_i,
    hash_16_i,  hash_8_i,   hash_4_i,   hash_2_i,  hash_i
};
function   func[10]   = { 
    hash_512, hash_256, hash_128, hash_64, hash_32,
    hash_16,  hash_8,   hash_4,   hash_2,  hash
};
int        fnc[10]    = { 512, 256, 128, 64, 32, 16, 8, 4, 2, 1 };


uint64_t fnv1a_hash(const unsigned char* const data, const size_t len) {
    uint64_t hash = 0xcbf29ce484222325;
    const uint64_t prime = 0x100000001b3;
    
    for(size_t i = 0; i < len; i++) {
        hash ^= data[i];
        hash *= prime;
    }

    return hash;
}
void set_hashes(std::vector<uint64_t>& hashes, std::vector<std::string>& strings) {
    for(size_t i = 0; i < strings.size(); i++) 
        hashes.push_back(fnv1a_hash((unsigned char*)(&strings[i][0]), strings[i].size()));
}


void set_map(std::unordered_map<uint64_t, std::list<size_t>>& map,
             std::vector<uint64_t>& hashes, std::vector<bool>& sm_hashes,
             uint64_t (*hash_i)(const uint64_t* const),
             uint64_t (*hash)(const uint64_t* const, uint64_t pr_hash)) {
    if(sm_hashes.size() > 0) {
        uint64_t h = hash_i(&hashes[0]);
        if(0 == sm_hashes[0]) map[h].push_back(0);
        
        for(size_t i = 1; i < sm_hashes.size(); i++) {
            h = hash(&hashes[i], h);
            if(1 == sm_hashes[i]) continue;
            map[h].push_back(i);
        }
    }
}
void set_vec(std::vector<std::pair<uint64_t, size_t>>& vec,
             std::vector<uint64_t>& hashes, std::vector<bool>& sm_hashes,
             uint64_t (*hash_i)(const uint64_t* const),
             uint64_t (*hash)(const uint64_t* const, uint64_t pr_hash)) {
    if(sm_hashes.size() > 0) {
        uint64_t h = hash_i(&hashes[0]);
        if(0 == sm_hashes[0]) vec.push_back({h, 0});
        
        for(size_t i = 1; i < sm_hashes.size(); i++) {
            h = hash(&hashes[i], h);
            if(1 == sm_hashes[i]) continue;
            vec.push_back({h, i});
        }
    }
}
void find(std::unordered_map<uint64_t, std::list<size_t>>& map_dat1,
              std::vector<std::pair<uint64_t, size_t>>& vec2,
              std::vector<std::string>& dat1, std::vector<std::string>& dat2,
              std::vector<bool>& sm_hashes1, std::vector<bool>& sm_hashes2,
              const size_t step) {
    for(size_t iv2 = 0; iv2 < vec2.size(); iv2++) {
        size_t pos2 = vec2[iv2].second;
        if(sm_hashes2[pos2]) continue;
        auto res = map_dat1.find(vec2[iv2].first);
        if(res != map_dat1.end()) {
            auto list_dat1 = res->second;
            for(auto it1 = list_dat1.begin(); it1 != list_dat1.end(); it1++) {
                size_t k = 0;
                for(; k < step; k++) {
                    if((pos2 + k >= sm_hashes2.size()) || (*it1 + k >= sm_hashes1.size())) break;
                    if(sm_hashes2[pos2 + k] || sm_hashes1[*it1 + k]) break;
                    if(dat2[pos2 + k] != dat1[*it1 + k]) break;
                }
                if(step != k) continue;
                else {
                    for(size_t k = 0; k < step; k++) { sm_hashes1[*it1 + k] = 1; sm_hashes2[pos2 + k] = 1; }
                    list_dat1.erase(it1);
                    break;
                }
            }
        }
    }
}


void readlines(std::vector<std::string>& lines, FILE* file, const std::string& symbols) {
    int c;
    std::string t;
    while(EOF != (c = getc(file))) {
        size_t i = 0;
        for(; i < symbols.size(); i++) {
            if(symbols[i] == c) break;
        }
        
        if(i < symbols.size()) {
            t.push_back(c);
            lines.push_back(std::move(t));
        }
        else t.push_back(c);
    }
    
    if(t.size()) lines.push_back(std::move(t));
}


int main(int argc, char **argv) {
    if(argc < 3) {
        std::cerr << "Argument error. Low number of expected arguments: " << argc << ". Expected: " << 3 << ".\n";
        std::cerr << "Usage example:\n";
        std::cerr << "Application input_file1 input_file2\n";
        return -1;
    }
    
    const std::string file1_name = argv[1];
    const std::string file2_name = argv[2];   
    if(file1_name == file2_name) {
        std::cerr << "Argument error. The first and second file names cannot be the same.\n";
        return -1;
    }
 
    FILE* file1;
    FILE* file2;       
    if(NULL == (file1 = fopen64(file1_name.c_str(), "rb"))) {
       std::cerr << "Argument error. The specified file could not be found (";
       std::cerr << file1_name << ").\n"; 
       return -1;
    }
    if(NULL == (file2 = fopen64(file2_name.c_str(), "rb"))) {
       std::cerr << "Argument error. The specified file could not be found (";
       std::cerr << file2_name << ").\n"; 
       return -1;
    }   

    std::vector<std::string> dat1;
    std::vector<std::string> dat2;
    readlines(dat1, file1, "\n");
    readlines(dat2, file2, "\n");
    std::vector<bool> sm_hashes1(dat1.size());
    std::vector<bool> sm_hashes2(dat2.size());
    
    
    for(size_t i = 0; i < 512; i++) {
        dat1.push_back("");
        dat2.push_back("");
    }
    std::vector<uint64_t> hashes1;
    std::vector<uint64_t> hashes2;
    set_hashes(hashes1, dat1);
    set_hashes(hashes2, dat2);
    

    std::vector<std::pair<uint64_t, size_t>> vec2;
    std::unordered_map<uint64_t, std::list<size_t>> map1;
    for(size_t i = 0; i < 10; i++) {
        set_map(map1, hashes1, sm_hashes1, func_i[i], func[i]);
        set_vec(vec2, hashes2, sm_hashes2, func_i[i], func[i]);    
        find(map1, vec2, dat1, dat2, sm_hashes1, sm_hashes2, fnc[i]);
        map1.clear();
        vec2.clear();
    }
    
    
    if(argc > 3) {
        std::cout << "Changes:\n";
        const std::string arg = argv[3];
        if(arg == "-rem") {
            for(size_t i = 0; i < sm_hashes1.size(); i++) {
                if(0 == sm_hashes1[i]) printf("\033[1;31m %s", dat1[i].c_str());
                else printf("\033[1;35m %s", dat1[i].c_str());
            }
        }
        else if (arg == "-add") {
            for(size_t i = 0; i < sm_hashes2.size(); i++) {
                if(0 == sm_hashes2[i]) printf("\033[1;32m %s", dat2[i].c_str());
                else printf("\033[1;35m %s", dat2[i].c_str());
            }
        }
    }
    
    printf("\033[0m %s", "\n");
    
    return 0;
}

