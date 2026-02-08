#include <bits/stdc++.h>
#include <chrono>

using namespace std;
using namespace std::chrono;

typedef struct maiores {
    int maior;
    int pos;
} maiores ;

int overlap(string &A, string &B) {
    
    string s = B + "#" + A; 
    vector<int> pi(s.size(), 0);

    for (size_t i = 1; i < s.size(); i++) {
        int j = pi[i - 1];

        while (j > 0 && s[i] != s[j])
            j = pi[j - 1];
        
        if (s[i] == s[j])
            j++;
        
        pi[i] = j;
    }

    return pi.back();
}


vector<string> read_strings_from_file(string filename) {
 
    ifstream in(filename);
    if (!in.is_open()) {
        cerr << "Erro ao abrir arquivo: " << filename << endl;
        exit(1);
    }

    int n;
    in >> n;
    vector<string> x(n);
 
    for (int i = 0; i < n; i++)
        in >> x[i];
 
    return x;
}

string new_string (string &s1, string &s2, int x) {

    return s1 + s2.substr(x);
}

int main (int argc, char **argv) {

    vector<string> x;
    x = read_strings_from_file(argv[1]);
    auto start = steady_clock::now();
    int n = x.size();

    if (n == 0) {
        cout << '\n';
        return 0;
    }

    vector<int> v (n*n, 0);
    for (int i = 0; i < n; i++) 
        for (int j = 0; j < n; j++)
            v[i * n + j] = overlap(x[i], x[j]);

    int online = n;
    while (online > 1) {

        maiores original;
        // Encontra a posição do maior elemento
        original.maior = v[1];
        original.pos = 1;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (i != j && original.maior < v[i * n + j]) {
                    original.pos = i * n + j;
                    original.maior = v[original.pos];
                }

        int maior_i = original.pos / n;
        int maior_j = original.pos % n;

        string s1, s2;
        s1 = x[maior_i];
        s2 = x[maior_j];
        x[maior_i] = new_string(s1, s2, original.maior);
        x[maior_j] = "";

        // Elimino uma das linhas
        for (int j = 0; j < n; j++) {
            v[maior_j * n + j] = -1;
            v[j * n + maior_j] = -1;
        }
        
        // Recalcula overlap para nova string
        for (int j = 0; j < n; j++) {
            if (x[maior_i] != "" && x[j] != "") {
                v[maior_i * n + j] = overlap(x[maior_i], x[j]);
                v[j * n + maior_i] = overlap(x[j], x[maior_i]);
            }
            else {
                v[maior_i * n + j] = -1;
                v[j * n + maior_i] = -1;
            }
        }  
        online--; 
    }
    
    string result = x[0];
    int i = 0;
    result = x[i];
    while (result == "" and i < n-1) {
        i++;
        result = x[i];
    }

    auto end = steady_clock::now();
    auto elapsed = duration_cast<duration<double>>(end - start);
    cout << result << '\n';


        cout << "Tempo de execucao: "
         << elapsed.count()
         << " segundos\n";

}
