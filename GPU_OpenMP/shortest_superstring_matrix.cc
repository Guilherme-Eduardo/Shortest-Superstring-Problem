#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <chrono>
#include <omp.h>
#include <iterator>
#include <fstream>
#include <climits>
#include <vector>


/*Renomeando variáveis*/
#define standard_input  std::cin
#define standard_output std::cout

using namespace std::chrono;
using namespace std;


using Boolean = bool ;
using Size    = std::size_t ;
using String  = std::string ;

using InStream  = std::istream ;
using OutStream = std::ostream ;

/* Atalho para o par*/
template <typename T, typename U>
using Pair = std::pair <T, U> ;

/*Atalho para o set*/
template <typename T, typename C = std::less <T>>
using Set = std::set <T> ;

/*Representa o tamanho de T*/
template <typename T>
using SizeType = typename T :: size_type ;

template <typename T>
using Vector = std::vector<T>;



/**************************************************************************************************************************************************** */

/* Retorno o tamanho de uma variavel*/
template <typename C> inline auto
size (const C& x) -> SizeType <C>
{
    return x.size () ;
}

/* Verifica se existe 2 elementos no conjunto */
template <typename C> inline auto
at_least_two_elements_in (const C& c) -> Boolean
{
    return size (c) > SizeType <C> (1) ;
}


/*Retorna o primeiro elemento*/
template <typename T> inline auto
first_element (const Set <T>& x) -> T
{
    return *(x.begin ()) ;
}


/*Retorna o segundo elemento*/
template <typename T> inline auto
second_element (const Set <T>& x) -> T
{
    return *(std::next (x.begin ())) ;
}


/*Remove o elemento 'e' do conjunto X */
template <typename T> inline auto
remove (Set <T>& x, const T& e) -> Set <T>&
{
    x.erase (e) ;
    return x ;
}

/* Insere  o elemento e no conjunto x */
template <typename T> inline auto
push (Set <T>& x, const T& e) -> Set <T>&
{
    x.insert (e) ;
    return x ;
}


/* Verifica se o conjunto está vazio*/
template <typename C> inline auto
empty (const C& x) -> Boolean
{
    return x.empty () ;
}


/* Verifica se a string A é prefixo de B*/
Boolean is_prefix (const String& a, const String& b)
{
    if (size (a) > size (b))
        return false ;
    if ( !
            ( std::mismatch
                ( a.begin ()
                , a.end   ()
                , b.begin () )
                    .first == a.end () ) )
        return false ;
    return true ;
}


void time_evaluation(const String& function_name,
                     steady_clock::time_point start,
                     steady_clock::time_point end)
{
    auto elapsed = duration_cast<duration<double>>(end - start);
    standard_output << function_name
         << " - Duração: " << elapsed.count() << " segundos." << std::endl;
}


/* Retorna o sufixo a partir do indice i*/
inline auto
suffix_from_position (const String& x, SizeType <String> i) -> String
{
    return x.substr (i) ;
}

/* Remove os n primeiros caracteres da string X */
inline auto
remove_prefix (const String& x, SizeType <String> n) -> String
{
    if (size (x) > n)
        return suffix_from_position (x, n) ;
    return x ;
}

/* Crie um conjunto com todos os sufixcs da string X */
auto
all_suffixes (const String& x) -> Set <String>
{
    Set <String> ss ;
    SizeType <String> n = size (x) ;
    while (--n) {
        ss.insert (x.substr (n)) ;
    }
    return ss ;
}

/* retorna o maior sufixo de A (Todas as possibilidades) que esta na string B*/
auto
commom_suffix_and_prefix (const String& a, const String& b) -> String
{
    if (empty (a)) return "" ;
    if (empty (b)) return "" ;
    String x = "" ;
    for (const String& s : all_suffixes (a)) {
        if (is_prefix (s, b) && size (s) > size (x)) {
            x = s ;
        }
    }
    return x ;
}

/* Calcula o valor do overlap (sobreposicao) do sufixo s em relação ao prefixo de t*/
inline auto
overlap_value (const String& s, const String& t) -> SizeType <String>
{
    return size (commom_suffix_and_prefix (s, t)) ;
}


// /* Faz a concatenação real das duas strings, colando pela sobreposição */
// auto
// overlap (const String& s, const String& t) -> String
// {
//     String c = commom_suffix_and_prefix (s, t) ;
//     return s + remove_prefix (t, size (c)) ;
// }


int overlap(const string &A, const string &B){
    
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

string overlap_merge(const string &A, const string &B)
{
    int k = overlap(A,B);
    return A + B.substr(k);
}



/* Remove o par do conjunto para inserir a fusao do overlap de a e b. Matriz linear */
Pair<int,int> find_best_pair(const vector<int>& matrix, int n)
{
    int size = n*n;
    int num_teams = 256;

    vector<int> best_vals(num_teams, INT_MIN);
    vector<int> best_poss(num_teams, -1);

    const int* data = matrix.data();
    int* best_vals_ptr = best_vals.data();
    int* best_poss_ptr = best_poss.data();

    #pragma omp target teams map(to:data[0:size]) \
                             map(from:best_vals_ptr[0:num_teams], \
                                      best_poss_ptr[0:num_teams]) \
                             num_teams(num_teams)
    {
        int team_id = omp_get_team_num();

        int local_best_val = INT_MIN;
        int local_best_pos = -1;

        #pragma omp parallel for
        for(int pos = team_id; pos < size; pos += num_teams)
        {
            int val = data[pos];

            if(val > local_best_val ||
              (val == local_best_val && pos < local_best_pos))
            {
                local_best_val = val;
                local_best_pos = pos;
            }
        }

        best_vals_ptr[team_id] = local_best_val;
        best_poss_ptr[team_id] = local_best_pos;
    }

    int best_val = INT_MIN;
    int best_pos = -1;

    for(int t = 0; t < num_teams; t++)
    {
        if(best_vals[t] > best_val ||
          (best_vals[t] == best_val && best_poss[t] < best_pos))
        {
            best_val = best_vals[t];
            best_pos = best_poss[t];
        }
    }

    return {best_pos / n, best_pos % n};
}




/* Imprime a saída */
inline auto
write_string_and_break_line (OutStream& out, String s) -> void
{
    out << s << std::endl ;
}

/* Le o tamanho da entrada*/
inline auto
read_size (InStream& in) -> Size
{
    Size n ;
    in >>  n ;
    return n ;
}

/* Le a string*/
inline auto
read_string (InStream& in) -> String
{
    String s ;
    in >>  s ;
    return s ;
}

/* Le n strings da entrada padrão*/
auto
read_strings_from_standard_input () -> Set <String>
{
    using N = SizeType <Set <String>> ;
    Set <String> x ;
    N n = N (read_size (standard_input)) ;
    while (n --) x.insert (read_string (standard_input)) ;
    return x ;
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

/* imprime o resultado no final do processo */
inline auto
write_string_to_standard_ouput (const String& s) -> void
{
    write_string_and_break_line (standard_output, s) ;
}

String shortest_superstring(vector<String> t)
{
    if(empty(t)) return "";

    int n = t.size();

    vector<int> matrix(n*n, -1);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if(i != j)
                matrix[i*n+j] = overlap(t[i], t[j]);

    int active = n;

    while(active > 1)
    {
        Pair<int,int> best = find_best_pair(matrix, n);

        int i = best.first;
        int j = best.second;

        t[i] = overlap_merge(t[i], t[j]);
        t[j] = "";

        #pragma omp target teams distribute parallel for map(tofrom:matrix.data()[0:n*n])
        for(int k = 0; k < n; k++)
        {
            matrix[j*n+k] = -1;
            matrix[k*n+j] = -1;
        }

        #pragma omp target teams distribute parallel for map(tofrom:matrix.data()[0:n*n])
        for(int k = 0; k < n; k++)
        {
            if(t[k] != "" && k != i)
            {
                matrix[i*n+k] = overlap(t[i], t[k]);
                matrix[k*n+i] = overlap(t[k], t[i]);
            }
            else
            {
                matrix[i*n+k] = -1;
                matrix[k*n+i] = -1;
            }
        }

        active--;
    }

    for(auto &s : t)
        if(s!="") return s;

    return "";
}

/******************************************************************************************************************************* */


auto
main (int argc, char const* argv[]) -> int
{
    vector<string> v;
    v = read_strings_from_file(argv[1]);
    auto start = steady_clock::now();
    String t = shortest_superstring (v);
    auto end = steady_clock::now();

    auto elapsed = duration_cast<duration<double>>(end - start);
    write_string_to_standard_ouput(t);

    cout << "Tempo de execucao: " << elapsed.count() << " segundos\n";
    return 0 ;
}
