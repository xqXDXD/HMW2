#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <set>

class OpenTable{
    private:
    int M;
    int* table;
    int method;//1- квадр.;2-двойной;

    int get_method(int key,int i){
        int h1 = key% M;
        if(method==1){
            return(h1+i*i)%M;
        }
        else if(method==2){
            int h2 = 1+(key%(M-1));
            return (h1+i*h2)%M;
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
        int fakekey = key;
        int i=0;
        while(i<M){
    
            int h1 = get_method(fakekey,i);
            if(table[get_method(fakekey,i)]==-1){table[get_method(fakekey,i)]=fakekey; return ;}
            int hnew = table[h1]%M;
            int hown=fakekey%M;
            if(hown>hnew){int keynew = table[get_method(fakekey,i)];table[get_method(fakekey,i)]=fakekey; fakekey = keynew;}
            ++i;
        }
    

        return ;
    }

    int search(int key){
        int i =0;

        while(i<M){
            int index = get_method(key,i);
            if( table[index]==-1){
                return -1;
            }
            if(table[index]%M>key%M){return -1;}
            if(table[index]==key){return i+1;}
            ++i;
        }


        return -1;
    }
        int search_probes(int key) {
        int i = 0;
        while (i < M) {
            int index = get_method(key, i);
            if (table[index] == -1) return i + 1; 
            if (table[index] == key) return i + 1;
            if(table[index]%M>key%M){return i+1;}
            ++i;
        }
        return M;
    }

    ~OpenTable(){
        delete[] table;
    }
};



class OrdinaryOpenTable {
private:
    int M;
    int* table;
    int method; // 1 - квадр., 2 - двойной

    int get_method(int key, int i) {
        int h1 = key % M;
        if (method == 1) return (h1 + i * i) % M;
        if (method == 2) {
            int h2 = 1 + (key % (M - 1));
            return (h1 + i * h2) % M;
        }
        return -1;
    }
public:
    OrdinaryOpenTable(int size, int methodout) {
        M = size; method = methodout;
        table = new int[M];
        for (int i = 0; i < M; ++i) table[i] = -1;
    }
    void insert(int key) {
        int i = 0;
        while (i < M) {
            int index = get_method(key, i);
            if (table[index] == -1) {
                table[index] = key; return;
            }
            ++i;
        }
    }
    int search(int key) {
        int i = 0;
        while (i < M) {
            int index = get_method(key, i);
            if (table[index] == -1) return -1;
            if (table[index] == key) return i + 1;
            ++i;
        }
        return -1;
    }
    int search_probes(int key) {
        int i = 0;
        while (i < M) {
            int index = get_method(key, i);
            if (table[index] == -1) return i + 1;
            if (table[index] == key) return i + 1;
            ++i;
        }
        return M;
    }
    ~OrdinaryOpenTable() { delete[] table; }
};

int main() {
    const int M = 101;
    std::vector<int> test_sizes = {50, 60, 70, 80, 90};

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 1000000);

    std::cout << std::left << std::setw(6) << "N" 
              << std::setw(22) << "Обычное квадр." 
              << std::setw(22) << "Упоряд. квадр." 
              << std::setw(22) << "Обычное двойное" 
              << std::setw(22) << "Упоряд. двойное" << "\n";
    std::cout << std::string(90, '-') << "\n";

    for (int N : test_sizes) {
        std::set<int> unique_keys;
        while (unique_keys.size() < N) {
            unique_keys.insert(dist(gen));
        }
        std::vector<int> keys(unique_keys.begin(), unique_keys.end());

     
        OrdinaryOpenTable quad(M, 1);
        OrdinaryOpenTable dbl(M, 2);
      
        OpenTable ord_quad(M, 1);
        OpenTable ord_dbl(M, 2);

        for (int k : keys) {
            quad.insert(k);
            dbl.insert(k);
            ord_quad.insert(k);
            ord_dbl.insert(k);
        }

      
        double q_s = 0, d_s = 0, oq_s = 0, od_s = 0;
        for (int k : keys) {
            q_s += quad.search(k);
            d_s += dbl.search(k);
            oq_s += ord_quad.search(k);
            od_s += ord_dbl.search(k);
        }

     
        std::vector<int> missing_keys;
        while (missing_keys.size() < N) {
            int candidate = dist(gen);
            if (unique_keys.find(candidate) == unique_keys.end()) {
                missing_keys.push_back(candidate);
            }
        }

        double q_f = 0, d_f = 0, oq_f = 0, od_f = 0;
        for (int k : missing_keys) {
            q_f += quad.search_probes(k);
            d_f += dbl.search_probes(k);
            oq_f += ord_quad.search_probes(k);
            od_f += ord_dbl.search_probes(k);
        }

 std::cout << std::left << std::setw(6) << N;
        
        std::cout << std::fixed << std::setprecision(2) << std::setw(22) 
                  << ((q_s / N)) << " / " << ((q_f / N));
                  
        std::cout << std::fixed << std::setprecision(2) << std::setw(22) 
                  << ((oq_s / N)) << " / " << ((oq_f / N));
                  
        std::cout << std::fixed << std::setprecision(2) << std::setw(22) 
                  << ((d_s / N)) << " / " << ((d_f / N));
                  
        std::cout << std::fixed << std::setprecision(2) << std::setw(22) 
                  << ((od_s / N)) << " / " << ((od_f / N)) << "\n";
    }

    return 0;
}