#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool anagramasON(const string& a, const string& b) {
    if (a.length() != b.length()) {
        return false;
    }

    vector<int> contador(26, 0);

    for (char c : a) {
        contador[c - 'a']++;
    }

    for (char c : b) {
        contador[c - 'a']--;
    }

    for (int i = 0; i < 26; i++) {
        if (contador[i] != 0) {
            return false;
        }
    }

    return true;
}

bool anagramasONlogN(const string& a, const string& b) {
    if (a.length() != b.length()) {
        return false;
    }

    string copiaA = a;
    string copiaB = b;

    sort(copiaA.begin(), copiaA.end());
    sort(copiaB.begin(), copiaB.end());

    return copiaA == copiaB;
}

bool anagramasON2(const string& a, const string& b) {
    if (a.length() != b.length()) {
        return false;
    }

    string copiaB = b;

    for (int i = 0; i < a.length(); i++) {
        bool achou = false;

        for (int j = 0; j < copiaB.length(); j++) {
            if (a[i] == copiaB[j]) {
                copiaB[j] = '*';
                achou = true;
                break;
            }
        }

        if (!achou) {
            return false;
        }
    }

    return true;
}

int main() {
    string testes[][2] = {
        {"amor", "roma"},         // Anagramas
        {"listen", "silent"},     // Anagramas
        {"abc", "bca"},           // Anagramas
        {"aabb", "abab"},         // Anagramas
        {"abc", "abd"},           // Não anagrams
        {"abc", "ab"},            // Não ...
        {"aabb", "abbb"},         // Não ...
        {"", ""},                 // Anagramas?
        {"hello", "world"}        // Não
    };

    int numTestes = std::size(testes);

    for (int i = 0; i < numTestes; i++) {
        cout << '"' << testes[i][0] << "\" & \"" << testes[i][1] << "\" -> "
             // << (anagramasON(testes[i][0], testes[i][1])
             // << (anagramasONlogN(testes[i][0], testes[i][1])
             << (anagramasON2(testes[i][0], testes[i][1])  ? "Anagramas" : "Nao anagramas")
             << endl;
    }

    return 0;
}