//
// Created by IFPE on 15/07/2025.
//

#include "graph.h"

vector<int> overloaded(Graph capacity, Graph traffic) {
    int n = capacity.size();
    vector<int> trafego_entrada(n, 0);
    vector<int> capacidade_saida(n, 0);

    for (int u = 0; u < n; u++) {
        for (int v : traffic.neighbors(u)) {
            trafego_entrada[v] += traffic.weight(u, v);
        }

        for (int v : capacity.neighbors(u)) {
            capacidade_saida[u] += capacity.weight(u, v);
        }
    }

    vector<int> res;
    for (int i = 0; i < n; i++) {
        if (trafego_entrada[i] > capacidade_saida[i]) {
            res.push_back(i);
        }
    }

    return res;
}

// int main() {
void network() {
    cout << endl << "*** Testando Network ***" << endl << endl;

    // Grafo de capacidade da rede
    Graph capacity(6);
    capacity.edge(0, 1, 10);
    capacity.edge(0, 2, 5);
    capacity.edge(1, 2, 3);
    capacity.edge(1, 3, 3);
    capacity.edge(2, 4, 3);
    capacity.edge(4, 3, 4);
    capacity.edge(3, 5, 12);
    capacity.edge(5, 4, 8);

    // Grafo de trafego atual da rede
    Graph traffic(6);
    traffic.edge(0, 1, 7);
    traffic.edge(0, 2, 2);
    traffic.edge(1, 2, 4);
    traffic.edge(1, 3, 2);
    traffic.edge(2, 4, 3);
    traffic.edge(4, 3, 4);
    traffic.edge(3, 5, 8);
    traffic.edge(5, 4, 8);

    auto over = overloaded(capacity, traffic);

    cout << "Sobrecarregados: "; // 1 2 4
    for (int i : over) cout << i << " ";
    cout << endl;

}
