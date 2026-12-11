#include <queue>
#include <set>

#include "graph.h"

// Criação da aresta src --> dst
void Graph::edge(int src, int dst, int w) {
	if (src < 0 || src >= adj.size()) throw std::runtime_error("Src invalido");
	if (dst < 0 || dst >= adj.size()) throw std::runtime_error("Dst invalido");
    if (w   < 0) throw std::runtime_error("Distancia/peso invalido");

    adj[src].push_back({dst, w});
}

// Grau de saída: src -> dst
int Graph::degree(int src) const {
    if (src < 0 || src >= adj.size()) throw std::runtime_error("Src invalido");

    return adj[src].size();
}

list<int> Graph::neighbors(int src) const {
    if (src < 0 || src >= adj.size()) throw std::runtime_error("Src invalido");

    list<int> res;
    for (const auto &aresta : adj[src]) {
        res.push_back(aresta.first);
    }
    return res;
}

int Graph::weight(int src, int dst) const {
    if (src < 0 || src >= adj.size()) throw std::runtime_error("Src invalido");
    if (dst < 0 || dst >= adj.size()) throw std::runtime_error("Dst invalido");

    for (const auto &aresta : adj[src]) {
        if (aresta.first == dst) {
            return aresta.second;
        }
    }
    return -1;
}

void Graph::print() const {
	for (int i = 0; i < this->size(); i++) {
		int d = this->degree(i);
		cout << i << "(" << d << "): ";
		list<int> nei = this->neighbors(i);
		for (int dst : nei) {
			int w = this->weight(i, dst);
			cout << dst << "[" << w << "]; ";
		}
		cout << endl;
	}
}


bool Graph::isConnected() const {
    int n = adj.size();
    if (n == 0) {
        return true;
    }

    vector<int> grupo(n);
    for (int i = 0; i < n; i++) {
        grupo[i] = i;
    }

    for (int u = 0; u < n; u++) {
        for (const auto &aresta : adj[u]) {
            int v = aresta.first;
            int grupo_origem = grupo[u];
            int grupo_destino = grupo[v];

            if (grupo_origem != grupo_destino) {
                for (int k = 0; k < n; k++) {
                    if (grupo[k] == grupo_destino) {
                        grupo[k] = grupo_origem;
                    }
                }
            }
        }
    }

    for (int i = 1; i < n; i++) {
        if (grupo[i] != grupo[0]) {
            return false;
        }
    }

    return true;
}

// -------- PRAT 09 --------------//

// Busca em profundidade
list<int> Graph::dfs(int src) {
    if (src < 0 || src >= adj.size())
        throw std::runtime_error("Src invalido");

	list<int> result;
	vector<bool> visited(adj.size(), false);

	DFS(src, visited, result);

	return result;
}

// Busca em profundidade
void Graph::DFS(int src, vector<bool> &visited, list<int> &result) {
    visited[src] = true;
    result.push_back(src);

    for (const auto &aresta : adj[src]) {
        int vizinho = aresta.first;
        if (!visited[vizinho]) {
            DFS(vizinho, visited, result);
        }
    }
}

// Busca em largura
list<int> Graph::bfs(int src) {
    if (src < 0 || src >= adj.size())
        throw std::runtime_error("Src invalido");

	list<int> result;
    vector<bool> visited(adj.size(), false);

	BFS(src, visited, result);

	return result;
}

// Busca em largura
void Graph::BFS(int src, vector<bool> &visited, list<int> &result) {
    queue<int> fila;
    visited[src] = true;
    fila.push(src);

    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();
        result.push_back(atual);

        for (const auto &aresta : adj[atual]) {
            int vizinho = aresta.first;
            if (!visited[vizinho]) {
                visited[vizinho] = true;
                fila.push(vizinho);
            }
        }
    }
}

bool Graph::has_cycle() const {
    for (int i = 0; i < adj.size(); i++) {
        if (has_cycle(i)) return true;
    }
    return false;
}

bool Graph::has_cycle(int src) const {
    if (src < 0 || src >= adj.size())
        throw std::runtime_error("Src invalido");

    vector<bool> visited(adj.size(), false);

    return has_cycle(src, visited);
}

bool Graph::has_cycle(int src, vector<bool> &visited) const {
    if (visited[src]) {
        return true;
    }

    visited[src] = true;

    for (const auto &aresta : adj[src]) {
        int vizinho = aresta.first;
        if (has_cycle(vizinho, visited)) {
            return true;
        }
    }

    visited[src] = false;
    return false;
}

bool Graph::reacheable(int src, int dst) const {
    if (src < 0 || src >= adj.size())
        throw std::runtime_error("Src invalido");

    if (dst < 0 || dst >= adj.size())
        throw std::runtime_error("Dst invalido");

    if (src == dst) {
        return true;
    }

    vector<bool> visited(adj.size(), false);
    queue<int> fila;

    visited[src] = true;
    fila.push(src);

    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();

        if (atual == dst) {
            return true;
        }

        for (const auto &aresta : adj[atual]) {
            int vizinho = aresta.first;
            if (!visited[vizinho]) {
                visited[vizinho] = true;
                fila.push(vizinho);
            }
        }
    }

    return false;
}

void Graph::dijkstra(int src, vector<int> &prev, vector<long> &dist) {
    set<pair<long, int>> fila;

    dist[src] = 0;
    prev[src] = -1;
    fila.insert({0, src});

    while (!fila.empty()) {
        auto menor = *fila.begin();
        fila.erase(fila.begin());

        int u = menor.second;

        for (const auto &aresta : adj[u]) {
            int v = aresta.first;
            int peso = aresta.second;

            if (dist[u] + peso < dist[v]) {
                fila.erase({dist[v], v});
                dist[v] = dist[u] + peso;
                prev[v] = u;
                fila.insert({dist[v], v});
            }
        }
    }
}

list<int> Graph::spf(int src, int dst) {
    if (src < 0 || src >= this->size())
        throw std::runtime_error("Src invalido");

    if (dst < 0 || dst >= this->size())
        throw std::runtime_error("Dst invalido");

	vector<int> prev(adj.size(), -1);     // vértices anteriores
    vector<long> dist(adj.size(), 99999); // distâncias acumuladas; 99999 = INF

    dijkstra(src, prev, dist);

    list<int> result;						    // retorno menor caminho

	path(dst, prev, result);				// extrair caminho em result

	return result;
}


void Graph::path(int src, const vector<int> &prev, list<int> &result) {
	if (src < 0) return;
	path(prev[src], prev, result);
	result.push_back(src);
}

// Para facilitar a exibi??o de listas de v?rtices
ostream & operator <<(ostream &out, const list<int> &l) {
	for (int i : l) out << i << " ";
	return out;
}

void graph() {
	cout << endl << "*** Testando Grafo ***" << endl << endl;

	Graph graph1(6);		// Connected
	graph1.edge(0, 1, 4);
	graph1.edge(0, 2, 2);
	graph1.edge(1, 2, 5);
	graph1.edge(1, 3, 10);
	graph1.edge(2, 4, 3);
	graph1.edge(4, 3, 4);
	graph1.edge(3, 5, 11);
	graph1.edge(5, 1, 11);

	Graph graph2(9);		// Connected
	graph2.edge(0, 1, 4);
	graph2.edge(0, 7, 8);
	graph2.edge(1, 2, 8);
	graph2.edge(1, 7, 11);
	graph2.edge(2, 3, 7);
	graph2.edge(2, 5, 4);
	graph2.edge(2, 8, 2);
	graph2.edge(3, 4, 9);
	graph2.edge(3, 5, 14);
	graph2.edge(4, 5, 10);
	graph2.edge(5, 6, 2);
	graph2.edge(6, 7, 1);
	graph2.edge(6, 8, 6);
	graph2.edge(7, 8, 7);

	Graph graph3(6);		// Not connected
	graph3.edge(0, 1, 12);
	graph3.edge(0, 2, 2);
	graph3.edge(3, 4, 1);
	graph3.edge(4, 5, 10);

	// Pr?tica 08
	cout << "Graph1 is connected? " << (graph1.isConnected()?"YES":"NO") << endl; // YES
	graph1.print();
	cout << endl;

	cout << "Graph2 is connected? " << (graph2.isConnected()?"YES":"NO") << endl; // YES
	graph2.print();
	cout << endl;

	cout << "Graph3 is connected? " << (graph3.isConnected()?"YES":"NO") << endl; // NO
	graph3.print();
	cout << endl;

	// Pratica 09

	cout << endl;

	cout << "Graph1: " << endl;
	cout << "DFS(0): " << graph1.dfs(0) << endl; // 0 1 2 4 3 5
	cout << "BFS(0): " << graph1.bfs(0) << endl; // 0 1 2 3 4 5
	cout << "SPF(0, 5): " << graph1.spf(0, 5) << endl; // 0 2 4 3 5
    cout << "Has cycle: " << (graph1.has_cycle()?"yes":"no") << endl; // yes
    cout << "Reachable(0, 5): " << (graph1.reacheable(0, 5)?"yes":"no") << endl; // yes
    cout << "Reachable(5, 0): " << (graph1.reacheable(5, 0)?"yes":"no") << endl; // no
    cout << endl;

	cout << "Graph2: " << endl;
	cout << "DFS(0): " << graph2.dfs(0) << endl; // 0 1 2 3 4 5 6 7 8
	cout << "BFS(0): " << graph2.bfs(0) << endl; // 0 1 7 2 8 3 5 4 6
	cout << "SPF(0, 5): " << graph2.spf(0, 5) << endl; // 0 1 2 5
    cout << "Has cycle: " << (graph2.has_cycle()?"yes":"no") << endl; // no
    cout << "Reachable(0, 5): " << (graph2.reacheable(0, 5)?"yes":"no") << endl; // yes
    cout << "Reachable(5, 0): " << (graph2.reacheable(5, 0)?"yes":"no") << endl; // no
    cout << "Reachable(4, 8): " << (graph2.reacheable(4, 8)?"yes":"no") << endl; // yes
    cout << "Reachable(8, 4): " << (graph2.reacheable(8, 4)?"yes":"no") << endl; // no
    cout << endl;

	cout << "Graph3: " << endl;
	cout << "DFS(0): " << graph3.dfs(0) << endl; // 0 1 2
	cout << "BFS(0): " << graph3.bfs(0) << endl; // 0 1 2
	cout << "SPF(0, 5): " << graph3.spf(0, 5) << endl; // 5 ou vazio
    cout << "Has cycle: " << (graph3.has_cycle()?"yes":"no") << endl; // no
    cout << "Reachable(0, 5): " << (graph3.reacheable(0, 5)?"yes":"no") << endl; // no
    cout << "Reachable(3, 5): " << (graph3.reacheable(3, 5)?"yes":"no") << endl; // yes
    cout << "Reachable(1, 2): " << (graph3.reacheable(1, 2)?"yes":"no") << endl; // no
}

