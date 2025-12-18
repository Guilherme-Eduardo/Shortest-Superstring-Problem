#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <chrono>
#include <omp.h>
#include <vector>


/*Renomeando variáveis*/
#define standard_input  std::cin
#define standard_output std::cout

using namespace std::chrono;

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
    while (-- n) {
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


/* Faz a concatenação real das duas strings, colando pela sobreposição */
auto
overlap (const String& s, const String& t) -> String
{
    String c = commom_suffix_and_prefix (s, t) ;
    return s + remove_prefix (t, size (c)) ;
}


/* Remove o par do conjunto para inserir a fusao do overlap de a e b */
inline auto
pop_two_elements_and_push_overlap
        (Set <String>& ss, const Pair <String, String>& p) -> Set <String>&
{
    ss = remove (ss, p.first)  ;
    ss = remove (ss, p.second) ;
    ss = push   (ss, overlap (p.first, p.second)) ;
    return ss ;
}


/* 
    Gera todos os pares distintos do conjunto    
*/
auto
all_distinct_pairs(const Set<String>& ss) -> Set<Pair<String, String>>
{
    /* 
        Converto o conjunto (Set) de Strings na estrutura vetor
        para facilitar o acesso, pois o vetor é indexável
    */
    Set<Pair<String, String>> all_pairs;
    std::vector<String> vec(ss.begin(), ss.end());

    /* Região paralela -> Criação de threads*/
    #pragma omp parallel
    {
        /* Cada thread vai poder armazenar os conjuntos de pares em uma variavel local para depois concatenar na variavel global*/
        Set<Pair<String, String>> x;

        /* Loop aninhado -> isola tanto o i quanto o j ---> */
        #pragma omp for collapse(2)
        for (size_t i = 0; i < vec.size(); i++) {
            for (size_t j = i + 1; j < vec.size(); j++) {
                if (vec[i] != vec[j]) {
                    x.insert(make_pair(vec[i], vec[j]));
                }
            }
        }

        /* Cada thread transfere todos os seus pares de uma vez só para a variável global*/ 
        #pragma omp critical
        {
            all_pairs.insert (x.begin(), x.end());
        }
    }

    /* Retorne todos os pares distintos do conjunto */
    return all_pairs;
}


/*  
    Percorre todo os pares possiveis extrando o melhor valor de overlap (Sobreposição) entre pares
*/
auto
highest_overlap_value(const Set<Pair<String, String>>& sp) -> Pair<String, String>
{
    /* Converti para vector para poder ter o controle percorrendo o vetor durante o laço*/
    std::vector<Pair<String, String>> pairs(sp.begin(), sp.end());
    Pair<String, String> best_pair = pairs[0];

    int highest_value = overlap_value(best_pair.first, best_pair.second);

    /* Entramos na região paralelizavel -> são criadas conforme exportado na variável de ambiente*/
    #pragma omp parallel 
    {
        /*Cada thread criada irá receber um subconjunto de strings para realizar a comparação*/
        Pair<String, String> thread_best_pair = best_pair;
        int thread_value = highest_value;

        /* Aqui é distribuido os trabalhos para as threads criadas */
        #pragma omp for
        /*Cada thread percorre diferentes partes do vetor e vai realizar a comparação dos pares de strings a fim de encontrar o melhor valor de overlap*/
        for (int i = 0; i < (int)pairs.size(); i++) {
            int k = overlap_value(pairs[i].first, pairs[i].second);
            if (k > thread_value) {
                thread_value = k;
                thread_best_pair = pairs[i];
            }
        }

        /* Região critica => armazena o maior valor de overlap*/
        #pragma omp critical
        {
            if (thread_value > highest_value) highest_value = thread_value, best_pair = thread_best_pair;
        }
    }
    /* Retorne o melhor par com o melhor overlap*/
    return best_pair;
}


/*
    Gera todos os pares possíveis
    Escolhe um par com o maior overlap e o retorna
*/
auto
pair_of_strings_with_highest_overlap_value
        (const Set <String>& ss) -> Pair <String, String>
{
    /* retorne o maior overlap de todos os pares possiveis */    
    Set<Pair<String, String>> pairs = all_distinct_pairs(ss);
    Pair<String, String> best = highest_overlap_value(pairs);
    
    return best;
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

/* imprime o resultado no final do processo */
inline auto
write_string_to_standard_ouput (const String& s) -> void
{
    write_string_and_break_line (standard_output, s) ;
}

 /* Funçao principal */
String shortest_superstring (Set <String> t) {
    if (empty (t)) return "" ;

    double time_parallel = 0.0;
    auto start_total = steady_clock::now();

    /* Enquanto t tiver pelo menos 2 strings */
    while (at_least_two_elements_in (t)) {

        auto start_overlap = steady_clock::now();
        auto pair = pair_of_strings_with_highest_overlap_value(t);
        auto end_overlap = steady_clock::now();
        time_parallel += duration_cast<duration<double>>(end_overlap - start_overlap).count();

        t = pop_two_elements_and_push_overlap(t, pair);
    }

    write_string_to_standard_ouput (first_element (t)) ;

    auto end_total = steady_clock::now();
    auto total_time = duration_cast<duration<double>>(end_total - start_total).count();
    double seq_time = total_time - time_parallel;

    time_evaluation("Tempo_total", start_total, end_total);
    standard_output << "Tempo_paralelizável" << " - Duração: " << time_parallel << " segundos." << std::endl;
    standard_output << "Tempo_sequencial" << " - Duração: " << seq_time << " segundos." << std::endl;

    return "";
}


/******************************************************************************************************************************* */


auto
main (int argc, char const* argv[]) -> int
{
    Set <String> ss = read_strings_from_standard_input () ;
    String t = shortest_superstring (ss);
    return 0 ;
}
