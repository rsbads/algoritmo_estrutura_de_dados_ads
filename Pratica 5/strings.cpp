#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool comparar(const string &a, const string& b) {
    return a.length() < b.length();
}

vector<vector<string>> agrupar(vector<string> &strs) {
    vector<vector<string>> res;

    if (strs.empty()) {
        return res;
    }

    sort(strs.begin(), strs.end(), comparar);

    vector<string> grupo_atual;
    grupo_atual.push_back(strs[0]);

    for (int i = 1; i < strs.size(); i++) {
        if (strs[i].length() == strs[i - 1].length()) {
            grupo_atual.push_back(strs[i]);
        }
        else {
            res.push_back(grupo_atual);
            grupo_atual.clear();
            grupo_atual.push_back(strs[i]);
        }
    }

    res.push_back(grupo_atual);

    return res;
}

int main() {

    vector<string> strs = {"Redes", "IFPE", "Algoritmos", "Android",
                           "Complexidade", "IF", "PE", "Recife",
                           "TADS", "2025", "BubbleSort", "Git",
                           "GitHub", "Subversion", "Gradle", "Docker"};

    vector<vector<string>> groups = agrupar(strs);

    for (const auto &group : groups) {
        for (const auto &str : group) {
            cout << str << " ";
        }
        cout << endl;
    }

    return 0;
}