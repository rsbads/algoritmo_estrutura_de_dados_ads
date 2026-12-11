#include <iostream>
#include <map>
#include <ostream>
#include <vector>

using namespace std;

map<string, int> count_words(const vector<string> & text) {
    map<string, int> counts;

    for (string palavra : text) {
        for (int i = 0; i < palavra.length(); i++) {
            palavra[i] = tolower(palavra[i]);
        }
        counts[palavra]++;
    }

    return counts;
}

// int words() {
int main() {
    vector<string> text = {
        "o", "que", "eu", "faco", "hoje", "e", "o", "que", "eu", "faco",
        "amanha", "eu", "nao", "sei", "o", "que", "vou", "fazer", "mas",
        "eu", "sei", "que", "hoje", "vou", "estudar", "e", "amanha",
        "vou", "estudar", "tambem", "porque", "eu", "gosto", "de",
        "estudar", "e", "de", "aprender", "coisas", "novas", "eu",
        "gosto", "de", "ler", "livros", "e", "de", "ler", "textos",
        "mas", "as", "vezes", "eu", "nao", "tenho", "tempo", "para",
        "ler", "porque", "o", "dia", "e", "muito", "curto", "e",
        "o", "tempo", "passa", "muito", "rapido", "quando", "eu",
        "estou", "fazendo", "o", "que", "eu", "gosto", "de", "fazer",
        "eu", "gosto", "de", "ouvir", "musica", "e", "de", "conversar",
        "com", "os", "amigos", "porque", "os", "amigos", "sao",
        "importantes", "e", "a", "conversa", "faz", "o", "tempo",
        "passar", "mais", "rapido", "mas", "quando", "eu", "tenho",
        "trabalho", "para", "fazer", "eu", "preciso", "de", "tempo",
        "e", "de", "calma", "para", "fazer", "o", "trabalho", "bem",
        "eu", "sei", "que", "o", "trabalho", "e", "importante",
        "porque", "o", "trabalho", "ajuda", "as", "pessoas", "e",
        "as", "pessoas", "precisam", "de", "trabalho", "para",
        "viver", "bem", "e", "para", "ter", "uma", "vida", "boa"
    };

    vector<string> text2 = {
        "A", "estrutura", "de", "dados", "eh", "fundamental",
        "para", "organizar", "e", "processar", "informacoes",
        "de", "forma", "eficiente", ".", "Algoritmos", "bem",
        "projetados", "permitem", "resolver", "problemas",
        "complexos", "com", "menor", "custo", "computacional.",
        "Arvores", "binarias", "de", "busca", "facilitam",
        "a", "pesquisa", "de", "elementos", "e", "a",
        "manutencao", "de", "dados", "ordenados.", "Por",
        "isso,", "eh", "importante", "compreender", "como",
        "cada", "estrutura", "pode", "ser", "utilizada",
        "para", "melhorar", "o", "desempenho", "de",
        "um", "programa", "."
    };

    cout << endl << "**** Contando palavras ****" << endl;

    auto counts = count_words(text);

    for (const auto &par : counts) {
        cout << par.first << ": " << par.second << endl;
    }
    
    return 0;
}

