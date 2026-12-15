#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <set>
#include <algorithm>

class OpenTable{
    private:
    int M;
    int* table;
    int method;//1- линейный;2-квадр.;3-двойной;4-псевдослучайное

    int get_method(int key,int i){
        int h1 = key% M;
        if(method==1){
            return (h1+i)%M;
        }
        else if(method==2){
            return(h1+i*i)%M;
        }
        else if(method==3){
            int h2 = 1+(key%(M-1));
            return (h1+i*h2)%M;
        }
        else if (method==4){
            long long step = (long long)i * i + i * i * i; 
            return (h1 + step) % M;
        }
        return -1;
    }
    public:
    OpenTable(int size, int methodout){
        M = size;
        method = methodout;
        table = new int[M];
        for(int i =0;i<size;++i){
            table[i] = -1;
        }
    }
    void insert(int key){
        int i=0;
        while(table[get_method(key,i)]!=-1){
            ++i;
        }
        table[get_method(key,i)]=key;

        return ;
    }

    int search(int key){
        int i =0;

        while(i<M){
            int index = get_method(key,i);
            if(table[index]==key){return i+1;}
            if( table[index]==-1){
                return -1;
            }
            ++i;
        }


        return -1;
    }
        int search_probes(int key) {
        int i = 0;
        while (i < M) {
            int index = get_method(key, i);
            if (table[index] == key) return i + 1;
            if (table[index] == -1) return i + 1; 
            ++i;
        }
        return M;
    }

    ~OpenTable(){
        delete[] table;
    }
};


int main() {
    const int M = 101;
    std::vector<int> test_sizes = {50, 60, 70, 80, 90};

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 1000000);

    std::cout << std::left << std::setw(6) << "N" 
              << std::setw(15) << "Линейное" 
              << std::setw(15) << "Квадратич." 
              << std::setw(15) << "Псевдослуч." 
              << std::setw(15) << "Двойное" << "\n";
    std::cout << std::string(70, '-') << "\n";

    for (int N : test_sizes) {
        std::set<int> unique_keys;
        while (unique_keys.size() < N) {
            unique_keys.insert(dist(gen));
        }
        std::vector<int> keys(unique_keys.begin(), unique_keys.end());

        OpenTable linear(M, 1);
        OpenTable quad(M, 2);
        OpenTable pseudo(M, 4);
        OpenTable doubleHash(M, 3);

        for (int k : keys) {
            linear.insert(k);
            quad.insert(k);
            pseudo.insert(k);
            doubleHash.insert(k);
        }

        double total_linear_success = 0, total_quad_success = 0;
        double total_pseudo_success = 0, total_double_success = 0;
        for (int k : keys) {
            total_linear_success += linear.search(k);
            total_quad_success += quad.search(k);
            total_pseudo_success += pseudo.search(k);
            total_double_success += doubleHash.search(k);
        }

        std::vector<int> missing_keys;
        while (missing_keys.size() < N) {
            int candidate = dist(gen);
            if (unique_keys.find(candidate) == unique_keys.end()) {
                missing_keys.push_back(candidate);
            }
        }

        double total_linear_fail = 0, total_quad_fail = 0;
        double total_pseudo_fail = 0, total_double_fail = 0;
        for (int k : missing_keys) {
            total_linear_fail += linear.search_probes(k);
            total_quad_fail += quad.search_probes(k);
            total_pseudo_fail += pseudo.search_probes(k);
            total_double_fail += doubleHash.search_probes(k);
        }

        std::cout << std::left << std::setw(6) << N;
        
        std::cout << std::fixed << std::setprecision(2) << std::setw(15) 
                  << ((total_linear_success / N)) << " / " << ((total_linear_fail / N));
                  
        std::cout << std::fixed << std::setprecision(2) << std::setw(15) 
                  << ((total_quad_success / N)) << " / " << ((total_quad_fail / N));
                  
        std::cout << std::fixed << std::setprecision(2) << std::setw(15) 
                  << ((total_pseudo_success / N)) << " / " << ((total_pseudo_fail / N));
                  
        std::cout << std::fixed << std::setprecision(2) << std::setw(15) 
                  << ((total_double_success / N)) << " / " << ((total_double_fail / N)) << "\n";
    }

    return 0;
}