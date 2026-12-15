#pragma once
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

