#include <vector>
#include <iostream>

using namespace std;

void ordenar_cores(vector<int>& nums) {
    int qtd_cores = 4;
    vector<int> contador(qtd_cores, 0);

    for (int cor : nums) {
        contador[cor]++;
    }

    int pos = 0;
    for (int cor = 0; cor < qtd_cores; cor++) {
        for (int j = 0; j < contador[cor]; j++) {
            nums[pos] = cor;
            pos++;
        }
    }
}

int main() {
    vector test1 = {2, 0, 1, 3};
    vector test2 = {2, 3, 0, 2, 3, 1, 3, 1, 0};
    vector test3 = {1, 3, 0, 2, 0, 3, 1, 2, 0, 3, 1, 0, 2, 3, 2};

    ordenar_cores(test1); for (int v : test1) cout << v << " "; cout << endl;
    ordenar_cores(test2); for (int v : test2) cout << v << " "; cout << endl;
    ordenar_cores(test3); for (int v : test3) cout << v << " "; cout << endl;

    return 0;
}