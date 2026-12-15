#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <set>
#include <algorithm>
struct Node{
    int key;
    Node* next;
};

class ChainingTable{
    private:
    static const int size = 10;
    Node * table[size] ;
    public:
    ChainingTable() {
        for(int i = 0;i<10;i++){
            table[i] = nullptr;
        }
    }
    void insert(int key){
        int id = key % size;
        Node* newtable = table[id];
        Node* keytable = new Node{key,nullptr};
        if(!newtable){ table[id] = keytable; return;}
        while(newtable->next) newtable = newtable->next;
        newtable->next = keytable;
    }
    int search(int key){
        int id = key % size;
        int length=0;
        Node* newtable = table[id];
        while(newtable){ 
            length++;
            if(newtable->key == key){return length;}
            newtable = newtable->next;
    }
    return length;
    }
    ~ChainingTable(){
        for(int i =0;i<size;++i){
            Node* current = table[i];
            while(current){
                Node* toDel = current;
                current = current->next;
                delete toDel;
            }
        }
    }
};

class SortedChainingTable{
    private:
    static const int size = 10;
    Node* table[size];
    public:
    SortedChainingTable() {
        for(int i = 0;i<10;i++){
            table[i] = nullptr;
        }
    }

    void insert(int key){
        int id = key % size;
        Node* newtable = table[id];
        Node* newkey = new Node{key,nullptr};
        if(!newtable){table[id] = newkey; return;}
        if(newtable->key>key){Node* next = newtable; table[id] = newkey; newkey->next = next; return;}
        while(newtable->next){
            if(newtable->next->key > key){Node* next = newtable->next; newtable->next = newkey; newkey->next = next; return;} 
            newtable= newtable->next;
        }
        newtable->next = newkey;
        return ;
    }

     int search(int key){
        int id = key % size;
        int length=0;
        Node* newtable = table[id];
        while(newtable){ 
            length++;
            if(newtable->key > key){return length;}
            if(newtable->key == key){return length;}
            newtable = newtable->next;
    }
    return length;
    }   
    ~SortedChainingTable(){
        for(int i =0;i<size;++i){
            Node* current = table[i];
            while(current){
                Node* toDel = current;
                current = current->next;
                delete toDel;
            }
        }
    }
    
};

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 1000000);

    std::vector<int> test_sizes = {50, 100, 150, 200, 250};

    std::cout << std::left << std::setw(8) << "N" 
              << std::setw(25) << "Успешный (U / S)" 
              << std::setw(25) << "Безуспешный (U / S)" << "\n";
    std::cout << std::string(60, '-') << "\n";

    for (int N : test_sizes) {
        std::set<int> unique_keys;
        while (unique_keys.size() < N) {
            unique_keys.insert(dist(gen));
        }
        std::vector<int> keys(unique_keys.begin(), unique_keys.end());
        std::shuffle(keys.begin(), keys.end(), gen); 

        ChainingTable unsorted;
        SortedChainingTable sorted;
        for (int k : keys) {
            unsorted.insert(k);
            sorted.insert(k);
        }

        double total_unsorted_success = 0;
        double total_sorted_success = 0;
        for (int k : keys) {
            total_unsorted_success += unsorted.search(k);
            total_sorted_success += sorted.search(k);
        }
        
        std::vector<int> missing_keys;
       while (missing_keys.size() < N) {
            int candidate = dist(gen); 
            
        
            if (unique_keys.find(candidate) == unique_keys.end()) {
                missing_keys.push_back(candidate);
            }
        }

        double total_unsorted_fail = 0;
        double total_sorted_fail = 0;
        for (int k : missing_keys) {
            total_unsorted_fail += unsorted.search(k);
            total_sorted_fail += sorted.search(k);
        }

        std::cout << std::left << std::setw(8) << N 
                  << std::fixed << std::setprecision(2)
                  << (total_unsorted_success / N) << " / " << (total_sorted_success / N) << "           "
                  << (total_unsorted_fail / N) << " / " << (total_sorted_fail / N) << "\n";
    }

    return 0;
}