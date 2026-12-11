# Guia de Estudo Completo — Práticas 04 a 09 (AED)

Este guia reúne **tudo o que foi implementado nas Práticas 04, 05, 06, 07, 08 e 09**, escrito em linguagem direta para você abrir cada arquivo clicando nos links, entender cada linha e explicar com segurança ao professor.

> [!TIP]
> **Como abrir e rodar qualquer prática no CLion:**
> Cada pasta (`Pratica 4`, `Pratica 5`, `Pratica 6`, `pratica 7` e `pratica 8 e 9`) já tem o seu próprio `CMakeLists.txt` configurado. Ao abrir a pasta da prática no CLion (ou clicar com o botão direito no `CMakeLists.txt` → **Reload CMake Project**), os botões de **Run (▶)** de cada problema aparecem prontos no topo direito.

---

## Prática 04 — Lista Ordenada, Busca Binária e Complexidade

### Conceitos do Assunto (Teoria sem Complicação)
- **O que é Complexidade Computacional (Notação Big-O)?**
  Em vez de medir segundos no relógio (que mudam de um computador lento para um rápido), medimos **como a quantidade de passos cresce** quando o tamanho da entrada `N` aumenta. Na notação Big-O, ignoramos constantes fixas (por exemplo, `N/2` e `N/4` continuam sendo `O(N)`, porque se `N` dobrar, o trabalho também dobra).

| Complexidade | Nome popular | Exemplo nas práticas | Passos p/ `N = 50.000` (aprox.) |
| :--- | :--- | :--- | :--- |
| **`O(1)`** | Constante | Acesso em vetor `v[i]` / média na Hashtable | `1` passo |
| **`O(log N)`** | Logarítmica | Busca Binária / Árvore AVL | `~16` passos |
| **`O(N)`** | Linear | Busca Sequencial / Vetor contador | `50.000` passos |
| **`O(N log N)`** | Linearítmica | MergeSort / QuickSort / `std::sort` | `~800.000` passos |
| **`O(N²)`** | Quadrática | Bubble / Selection / Insertion Sort | `2.500.000.000` passos |

- **Por que manter uma Lista Ordenada e usar Busca Binária?**
  Em uma lista bagunçada, para ter certeza de que um número **não existe**, você é obrigado a olhar item por item até o final (`O(N)`). Já quando a lista está **ordenada**, você pode abrir direto no meio (como procurar uma palavra num dicionário): a cada comparação você joga **metade** da lista fora (`O(log N)`). O preço pago é na hora de **inserir** (`adicionar`), pois num vetor ordenado precisamos abrir espaço empurrando os maiores para a direita (`O(N)`).

### 1. Lista Ordenada e Buscas
- **Onde foi implementado:** [lista_ord.h](./Pratica%204/lista_ord.h#L15-L84)
- **Executáveis de teste:** `lista_ord` ([lista_ord.cpp](./Pratica%204/lista_ord.cpp)) e `lista_perf` ([lista_perf.cpp](./Pratica%204/lista_perf.cpp))

#### Como explicar cada função:
1. **`adicionar(v)`** ([lista_ord.h](./Pratica%204/lista_ord.h#L15-L25)):
   - Começa olhando do último item (`i = num_itens - 1`).
   - Enquanto o item atual for maior que `v`, empurra ele uma casa para a direita (`itens[i + 1] = itens[i]`).
   - Quando acha um número menor ou igual (ou chega no início), encaixa `v` na vaga aberta (`itens[i + 1] = v`) e aumenta `num_itens++`.
2. **`buscaSeq(v)` — `O(N)`** ([lista_ord.h](./Pratica%204/lista_ord.h#L27-L34)):
   - Olha de um em um do índice `0` até `num_itens - 1`. Quando acha, retorna `i + 1` (porque a lista do professor numera os elementos a partir do **1**). Se não achar, retorna `-1`.
3. **`buscaBin(v)` — `O(log N)`** ([lista_ord.h](./Pratica%204/lista_ord.h#L67-L84)):
   - Mantém `inicio` e `fim` e calcula `meio = (inicio + fim) / 2`.
   - Se `itens[meio] == v`, achou (`meio + 1`). Se o meio é menor que `v`, descarta a metade esquerda (`inicio = meio + 1`); se é maior, descarta a metade direita (`fim = meio - 1`).
4. **`buscaEsp(v)` — `O(N)` melhorada** ([lista_ord.h](./Pratica%204/lista_ord.h#L36-L65)):
   - Olha o elemento do `meio` uma única vez para escolher em qual metade procurar, e dentro do `for` para imediatamente se `itens[i] > v` (pois dali para frente só há valores maiores).
   - **Por que no `lista_perf` ela dá ~4x mais rápido que a sequencial, mas perde feio para a binária?** Porque andar `N/4` casas é 4x melhor que `N`, mas na matemática do Big-O `N/4` ainda é **`O(N)`** (~12.500 passos para 50.000 itens), enquanto a busca binária **`O(log N)`** resolve em no máximo **16 divisões**!

#### Saída esperada (`lista_ord`):
- Inteiros ordenados: `1: 4`, `2: 7`, `3: 9`, `4: 10`, `5: 11` e buscas `10 → 4`, `22 → -1`, `11 → 5`, `5 → -1`, `7 → 2`.
- Tarefas em ordem alfabética: `1: Aluguel [feita]`, `2: Cinema [nao feita]`, `3: Estudar [feita]`, `4: Feira [nao feita]`, `5: Lixo [nao feita]` e buscas `Feira → 4`, `Tarefa de casa → -1`, `Cinema → 2`, `Padaria → -1`.

---

### 2. K-ésimo Maior Valor (`KthLargest` — LC703)
- **Onde foi implementado:** [kth_largest.cpp](./Pratica%204/kth_largest.cpp#L13-L17) (executável `kth_largest`)
- **Como explicar:** A `ListaOrdenada` guarda as notas da menor para a maior. Os maiores ficam no fim: o 1º maior está em `tamanho()`, o 2º maior em `tamanho() - 1`, e o `k`-ésimo maior em **`scores.tamanho() - k + 1`**.
- **Saída esperada:** `3o maior eh 4`, depois `5`, `5`, `8`, `8`.

---

### 3. Checando Anagramas em 3 Complexidades
- **Onde foi implementado:** [anagramas.cpp](./Pratica%204/anagramas.cpp#L8-L70) (executável `anagramas`)
- **Como explicar:**
  - **`anagramasON2` (`O(N²)`):** Para cada letra de `a`, procura uma letra igual em `copiaB` e troca por `'*'` para não reutilizar a mesma letra. Dois `for` aninhados = `O(N²)`.
  - **`anagramasON` (`O(N)`):** Cria um placar `vector<int> contador(26, 0)` para `'a'..'z'`. Soma `+1` para cada letra de `a` e subtrai `-1` para cada letra de `b`. Se no fim as 26 posições forem `0`, são anagramas.
  - **`anagramasONlogN` (`O(N log N)`):** Copia as duas palavras, ordena as letras com `sort()` e compara `copiaA == copiaB`.
- **Saída esperada:** Os 4 primeiros pares e `"" & ""` dão `Anagramas`; os demais (`"abc" & "abd"`, `"abc" & "ab"`, `"aabb" & "abbb"`, `"hello" & "world"`) dão `Nao anagramas`.

---

## Prática 05 — Algoritmos de Ordenação

### Conceitos do Assunto (Teoria sem Complicação)
- **Por que Bubble, Selection e Insertion Sort são `O(N²)`?**
  Porque todos os três usam **dois laços aninhados** (`for` dentro de `for` ou `while` dentro de `for`) comparando elementos próximos: para colocar cada um dos `N` itens no lugar, eles podem percorrer quase `N` posições (`N × N = N²`). São ótimos e simples para listas pequenas, mas ficam lentos quando `N` cresce (ex.: 10.000 itens).
- **O que é "Dividir para Conquistar" (`MergeSort` e `QuickSort` — `O(N log N)`)?**
  Em vez de ordenar o vetor inteiro de uma vez, eles quebram o problema ao meio repetidas vezes (`log N` níveis de divisão) e resolvem partes menores:
  - **MergeSort:** Divide exatamente ao meio até sobrarem pedaços de 1 elemento, e na volta vai **intercalando (`merge`)** duas metades já ordenadas usando um vetor auxiliar `aux`. É **sempre `O(N log N)`**, mas gasta memória extra (`aux`).
  - **QuickSort:** Escolhe um elemento como **pivô** e **particiona (`partition`)** o próprio vetor: menores que o pivô vão para a esquerda, maiores vão para a direita. Não gasta vetor auxiliar e na prática costuma ser muito rápido (`O(N log N)` no caso médio, podendo cair para `O(N²)` só se o pivô escolhido for sempre o pior extremo).
- **Como o Counting Sort (`colors.cpp`) consegue ser `O(N)` sem comparar pares?**
  Toda ordenação baseada em comparar pares (`a < b`) tem limite mínimo `O(N log N)`. Só conseguimos `O(N)` quando **já conhecemos um intervalo pequeno de valores possíveis** (como cores `0..3` ou letras `'a'..'z'`): basta contar a frequência de cada valor num vetor contador e reescrever o resultado!

### 1. Algoritmos `O(N²)` e `O(N log N)`
- **Onde foi implementado:** [ordenacao.h](./Pratica%205/ordenacao.h#L17-L122) (executável `ordenacao` em [ordenacao.cpp](./Pratica%205/ordenacao.cpp))
- **Como explicar cada um:**
  1. **`bubblesort` (`O(N²)`)** ([ordenacao.h](./Pratica%205/ordenacao.h#L18-L27)): Compara vizinhos `array[j]` e `array[j + 1]` e troca com `swap` se estiverem fora de ordem, levando o maior para o final a cada rodada.
  2. **`selectionsort` (`O(N²)`)** ([ordenacao.h](./Pratica%205/ordenacao.h#L30-L41)): Procura o índice do `menor` valor do trecho restante e troca com a posição `i`.
  3. **`insertionsort` (`O(N²)`)** ([ordenacao.h](./Pratica%205/ordenacao.h#L44-L55)): Mesma ideia do `adicionar` da Prática 4 — pega `atual = array[i]` e empurra os anteriores maiores para a direita até achar onde encaixar.
  4. **`merge` do MergeSort (`O(N log N)`)** ([ordenacao.h](./Pratica%205/ordenacao.h#L59-L81)): Junta duas metades já ordenadas de `aux` (`start..mid-1` e `mid..finish`) para dentro de `array`, sempre escolhendo o menor entre `aux[esq]` e `aux[dir]`.
  5. **`partition` do QuickSort (`O(N log N)` médio)** ([ordenacao.h](./Pratica%205/ordenacao.h#L109-L122)): Escolhe o último elemento como `pivo`, passa todos os `<= pivo` para a esquerda (índice `pos`) e no fim coloca o pivô em `pos`, deixando menores à esquerda e maiores à direita.
- **Saída esperada (`ordenacao`):** Todos os 6 algoritmos exibem `ok`, e com `size = 10000` os algoritmos `O(N log N)` rodam ~100x mais rápido que os `O(N²)`.

---

### 2. Ordenando Cores em `O(N)` (Counting Sort)
- **Onde foi implementado:** [colors.cpp](./Pratica%205/colors.cpp#L6-L21) (executável `colors`)
- **Como explicar:** Conta quantas vezes cada cor (`0, 1, 2, 3`) aparece em `vector<int> contador(qtd_cores, 0)` e depois reescreve o vetor colocando todos os `0`, `1`, `2` e `3`. Para aceitar mais cores, basta aumentar `qtd_cores`.
- **Saída esperada:**
  - `0 1 2 3`
  - `0 0 1 1 2 2 3 3 3`
  - `0 0 0 0 1 1 1 2 2 2 2 3 3 3 3`

---

### 3. Agrupando Strings por Tamanho
- **Onde foi implementado:** [strings.cpp](./Pratica%205/strings.cpp#L7-L37) (executável `strings`)
- **Como explicar:** A função `comparar` retorna `a.length() < b.length()` para o `std::sort` deixar palavras de mesmo tamanho lado a lado. Depois um único `for` junta palavras vizinhas de mesmo tamanho em `grupo_atual`; toda vez que o tamanho muda, salva o grupo em `res` e começa outro.
- **Saída esperada:** 8 linhas em ordem crescente de tamanho (2 letras: `IF PE`, 3: `Git`, 4: `IFPE TADS 2025`, 5: `Redes`, 6: `Recife GitHub Gradle Docker`, 7: `Android`, 10: `Algoritmos BubbleSort Subversion`, 12: `Complexidade`).

---

## Prática 06 — Tabela de Espalhamento (Hashtable), `unordered_map` e `unordered_set`

### Conceitos do Assunto (Teoria sem Complicação)
- **O que é uma Tabela de Espalhamento (Hashtable)?**
  Imagine um armário com `M` gavetas numeradas de `0` até `M - 1`. Em vez de procurar uma ficha olhando gaveta por gaveta, usamos uma **função de espalhamento (`hash_function`)** que pega a chave (um nome, um número ou um CPF) e transforma em um número inteiro; depois fazemos `hash % M` para descobrir **instantaneamente (`O(1)`)** o número exato da gaveta onde guardar ou buscar!
- **O que é uma Colisão e como tratamos?**
  Como existem infinitos nomes/CPFs possíveis e poucas gavetas (ex.: 10 gavetas), às vezes duas chaves diferentes caem na **mesma gaveta** (ex.: `Joao` e `Everaldo` caírem na gaveta `4`). Isso se chama **colisão**.
  Na nossa `Hashtable`, resolvemos colisões por **encadeamento externo**: cada gaveta guarda uma pequena lista encadeada (`std::list`) com todos os pares `(chave, valor)` que caíram ali.
- **Quando usar `unordered_set` vs `unordered_map` da STL?**
  Ambos são Hashtables prontas do C++ (busca e inserção em **`O(1)` médio**, sem manter ordem alfabética/crescente):
  - **`std::unordered_set<Chave>` (Conjunto):** Guarda **apenas chaves únicas** (sem repetição). Ideal para responder rápido *"esse valor já apareceu?"* (como no `Two Sum`).
  - **`std::unordered_map<Chave, Valor>` (Dicionário/Mapa):** Associa uma **chave → valor** (como `palavra_ordenada → lista_de_anagramas`).

### 1. Hash de CPF e Implementação da `Hashtable`
- **Onde foi implementado:**
  - `hash_function<CPF>` em [hashtable.cpp](./Pratica%206/hashtable.cpp#L24-L38)
  - `insert`, `remove` e `search` em [hashtable.h](./Pratica%206/hashtable.h#L48-L77)
- **Executável de teste:** `hashtable`
- **Como explicar:**
  - **Hash do CPF:** Ignora `.` e `-`, transforma cada dígito em inteiro com `c - '0'` e soma `digito * peso` (`peso = 1..11`). Assim sempre dá positivo (não estoura o `long` de 32 bits do Windows) e diferencia CPFs com os mesmos dígitos em ordem invertida (`285`, `192`, `165`).
  - **`search(key)`:** Calcula a gaveta com `get_idx(key)` e procura `par.first == key` na `std::list` daquela gaveta.
  - **`remove(key)`:** Vai na gaveta `idx`, acha o par com iterador `it`, remove com `table[idx].erase(it)` e diminui `size--`.
  - **`insert(key, value)`:** Chama `remove(key)` primeiro (para substituir caso a chave já exista) e faz `table[idx].push_back({key, value})`.
- **Saída esperada:** Todas as buscas/remoções dão `[OK]`/`OK!`, encerrando com `****** HASHTABLE COMPLETA OK! *******`.

---

### 2. Agrupando Anagramas com `unordered_map`
- **Onde foi implementado:** [anagramas.cpp](./Pratica%206/anagramas.cpp#L10-L17) (executável `anagramas`)
- **Como explicar:** Para cada palavra `p`, cria uma cópia `chave` e ordena suas letras com `sort()`. Como anagramas ordenados ficam idênticos (ex.: `"roma"`, `"amor"`, `"mora"`, `"ramo"` viram `"amor"`), basta fazer `grupos[chave].push_back(p)` que todos caem no mesmo vetor do mapa!
- **Saída esperada:** 6 linhas agrupando cada família de anagramas (`casa saca`, `roma amor mora ramo`, `cora arco caro`, `gelo lego`, `ifpe fipe pife`, `rota ator`).

---

### 3. Two Sum Simplificado com `unordered_set`
- **Onde foi implementado:** [two_sum.cpp](./Pratica%206/two_sum.cpp#L14-L32) (executável `two_sum`)
- **Como explicar:** Coloca todos os números em `unordered_set<int> conjunto` (busca em `O(1)`). Depois, para cada `x`, calcula `complemento = target - x` e verifica `complemento != x && conjunto.contains(complemento)`. O `complemento != x` impede usar o mesmo número duas vezes (por isso o alvo `10` não usa `5 + 5` e dá `impossivel`). Complexidade total: `O(N)`.
- **Saída esperada:**
  - `12: 7 & 5`, `23: 7 & 16`, `-1: impossivel`, `17: 2 & 15`, `34: 11 & 23`, `16: 11 & 5`, `41: impossivel`, `10: impossivel`.

---

## Prática 07 — Árvore Binária de Busca (BST), AVL e `std::map`

### Conceitos do Assunto (Teoria sem Complicação)
- **O que é uma Árvore Binária de Busca (BST)?**
  É uma estrutura em formato de árvore onde cada nó tem um valor (`key`) e até dois filhos (`left` e `right`), obedecendo sempre a **regra de ouro da BST**:
  - Tudo na subárvore da **esquerda** é **menor** que o nó atual.
  - Tudo na subárvore da **direita** é **maior** que o nó atual.
  Graças a essa regra, buscar na árvore funciona igualzinho à busca binária: a cada nível que descemos, descartamos metade da árvore!
- **Qual o defeito da BST pura e por que existe a Árvore AVL?**
  Se você inserir números já em ordem crescente (`1, 7, 10, 16, 22...`) numa BST comum, todo mundo entra sempre à direita do anterior — a árvore entorta e vira um " varal" (uma lista encadeada de altura `N`), fazendo a busca piorar de `O(log N)` para **`O(N)`**!
  A **Árvore AVL** corrige isso sozinha: em cada nó ela calcula o **Fator de Balanceamento** `BF = altura(esquerda) - altura(direita)`. Se o `BF` sair do intervalo permitido `{-1, 0, +1}` (ou seja, chegar em `2` ou `-2`), ela aplica **rotações** (`rotateLeft` / `rotateRight`) para reequilibrar os galhos, garantindo altura sempre **`O(log N)`**!
- **Por que o percurso Em-Ordem (`esquerda → raiz → direita`) ordena os dados?**
  Porque pela regra da BST você visita primeiro todos os menores (esquerda), depois o valor do meio (raiz) e por último todos os maiores (direita).
- **Pergunta clássica de prova — `std::map` vs `std::unordered_map`:**
  - **`std::unordered_map` (Prática 6):** Usa **Hashtable**. Busca em `O(1)` médio, mas os elementos ficam **fora de ordem**.
  - **`std::map` (Prática 7):** Usa **Árvore Binária Balanceada** (Red-Black, prima da AVL). Busca em `O(log N)`, mas mantém todas as chaves **sempre ordenadas** (por isso o contador de palavras já imprime em ordem alfabética!).

### 1. Inserção, Busca e Sucessor na BST + Rotação à Direita na AVL
- **Onde foi implementado:**
  - `_insert`, `_search` e `_successor` em [bst.cpp](./pratica%207/bst.cpp#L13-L43) e [bst.cpp](./pratica%207/bst.cpp#L131-L152)
  - `rotateRight` em [avl.cpp](./pratica%207/avl.cpp#L77-L90)
- **Executável de teste:** `bst_avl` ([bst_avl.cpp](./pratica%207/bst_avl.cpp))

#### Como explicar ao professor:
1. **`_insert(_root, key)`** ([bst.cpp](./pratica%207/bst.cpp#L13-L27)):
   - Na BST, menores ficam sempre à **esquerda** e maiores à **direita**.
   - Se chegou num ponteiro nulo (`_root == nullptr`), cria o novo nó (`new Node(key)`).
   - Se `key < _root->key`, insere recursivamente à esquerda (`_root->left = _insert(...)`); se `key > _root->key`, insere à direita. Se for igual, **ignora** (chaves duplicadas quebrariam a AVL).
   - Antes de retornar `_root`, chama `updateH(_root)` para recalcular a altura do nó na volta da recursão.
2. **`_search(_root, key)`** ([bst.cpp](./pratica%207/bst.cpp#L29-L43)):
   - Igual à busca binária, só que descendo na árvore: se `_root == nullptr` não existe; se `key == _root->key` achou; se menor desce para `left`; se maior desce para `right`.
3. **`_successor(_root, succ, key)`** ([bst.cpp](./pratica%207/bst.cpp#L131-L152)):
   - É o espelho exato do `_predecessor` do professor: o sucessor de `key` é o menor número maior que `key`. Toda vez que descemos para a **esquerda** (`key < _root->key`), o nó atual é maior que `key`, então guardamos `succ = _root`. Quando encontramos o nó `key`, se ele tiver subárvore à direita, descemos uma vez à direita e depois tudo à esquerda!
4. **`rotateRight(node)` na AVL** ([avl.cpp](./pratica%207/avl.cpp#L77-L90)):
   - Quando a árvore pesa demais para a esquerda, o filho esquerdo `L` sobe para virar a nova raiz e o antigo pai `X` desce para a direita de `L` (`L->right = X`). O antigo filho direito de `L` (`LR`) passa a ser o filho esquerdo de `X` (`X->left = LR`).
   - Por fim, atualiza a altura **primeiro de `X`** (que agora está embaixo) e **depois de `L`** (que está em cima e depende da altura de `X`).

```mermaid
flowchart TD
    subgraph Antes["Antes de rotateRight(X)"]
        X1["X (desbalanceado)"] --> L1["L"]
        X1 --> R1["Subarvore Dir"]
        L1 --> LL1["LL"]
        L1 --> LR1["LR"]
    end
    subgraph Depois["Depois de rotateRight(X)"]
        L2["L (nova raiz)"] --> LL2["LL"]
        L2 --> X2["X (desceu)"]
        X2 --> LR2["LR (mudou de pai)"]
        X2 --> R2["Subarvore Dir"]
    end
```

#### Saída esperada (`bst_avl`):
- Tanto em `*** Testando BST ***` quanto em `*** Testando AVL ***`:
  - `Inserindo na arvore ... OK`
  - `Arvore eh valida: ...` (repare que na AVL, mesmo inserindo em ordem crescente `sort_insert = true`, a altura máxima fica baixinha, `4`, com fatores de balanceamento entre `-1` e `1`!)
  - Todos os testes de `Successor` e `Predecessor` dão `SIM`.
  - Todas as buscas e remoções dão `valida? SIM` e finalizam com **`Testes OK!`**.

---

### 2. Ordenando com Árvore (`_sort` / Tree Sort)
- **Onde foi implementado:** [bst.cpp](./pratica%207/bst.cpp#L53-L61) (executável `tree_sort` em [tree_sort.cpp](./pratica%207/tree_sort.cpp))
- **Como explicar:** Faz o percurso **em-ordem** (igualzinho ao `_show`): visita toda a esquerda (menores), dá `res.push_back(_root->key)` na raiz atual, e visita toda a direita (maiores). Como toda BST guarda menores à esquerda e maiores à direita, visitar nessa ordem já devolve os elementos 100% ordenados!
- **Saída esperada (`tree_sort`):**
  - `Antes:  2 7 11 15 12 1 35 16 23 5`
  - `Depois: 1 2 5 7 11 12 15 16 23 35`

---

### 3. Contando Palavras em Ordem Alfabética com `std::map`
- **Onde foi implementado:** [words.cpp](./pratica%207/words.cpp#L8-L19) e [words.cpp](./pratica%207/words.cpp#L65-L67) (executável `words`)
- **Como explicar:** Converte cada letra da palavra para minúscula com `tolower()` e faz `counts[palavra]++`. Como o `std::map` (diferente do `unordered_map` da Prática 6!) usa internamente uma árvore binária balanceada, ao percorrer `counts` com `for`, as palavras já saem **automaticamente em ordem alfabética**!
- **Saída esperada (`words`):** Lista em ordem alfabética de `a: 1`, `ajuda: 1`, `amanha: 2`, ..., até `vou: 3`.

---

## Práticas 08 e 09 — Grafos, Conectividade, Buscas (DFS/BFS) e Menor Caminho

### Conceitos do Assunto (Teoria sem Complicação)
- **O que é um Grafo?**
  É a estrutura usada para representar qualquer rede de conexões (cidades e estradas, roteadores de internet, peças de dominó, pré-requisitos de disciplinas):
  - **Vértices (ou nós):** Os pontos da rede (`0, 1, 2...`).
  - **Arestas:** As ligações entre dois vértices. Podem ser **direcionadas** (mão única: `src → dst`, como no nosso `Graph`) ou **não-direcionadas** (mão dupla: criamos ida e volta `a → b` e `b → a`, como no Dominó), e podem ter um **peso (`w`)** (distância, custo, tráfego ou capacidade).
  - **Lista de Adjacência (`adj`):** Forma eficiente de guardar o grafo: um vetor onde cada posição `u` guarda apenas a lista dos vizinhos para onde `u` aponta.
  - **Grau (`degree`):** Quantas arestas estão ligadas ao vértice (num grafo direcionado, **grau de saída** = quantas setas saem dele; **grau de entrada** = quantas setas chegam nele).
- **Grafo Conexo e Caminho/Ciclo de Euler (Dominó):**
  - **Conexo:** É possível sair de qualquer vértice e chegar em qualquer outro (ignorando mão única), ou seja, o grafo não está partido em "ilhas" isoladas.
  - **Caminho/Ciclo de Euler:** Passar por **todas as arestas exatamente uma vez** sem tirar o lápis do papel (igual encaixar todas as peças de dominó numa fileira só). Toda vez que você entra e sai de um número no meio da fileira, você gasta **2 pontas (par)** daquele número; só o **início** e o **fim** da fileira podem ter quantidade **ímpar** de pontas. Por isso a regra de Euler exige: **grafo conexo + no máximo 2 vértices de grau ímpar**!
- **Diferença entre as 3 Buscas em Grafos (resumo de ouro para responder ao professor):**

| Algoritmo | Estrutura auxiliar | Como caminha pelo grafo | Para que serve melhor |
| :--- | :--- | :--- | :--- |
| **`DFS` (Profundidade)** | Recursão (Pilha) | Vai **fundo** num caminho até bater num beco sem saída, depois volta (*backtracking*) | Achar **ciclos** (`has_cycle`), explorar labirintos e todos os caminhos |
| **`BFS` (Largura)** | Fila (`std::queue`) | Espalha **em ondas/camadas** (distância 1, depois 2, depois 3...) | Testar se chega (`reacheable`) e achar menor caminho **sem pesos** (menor nº de setas) |
| **`Dijkstra` (`SPF`)** | Fila de prioridade (`std::set`) | Escolhe sempre o vértice com **menor distância acumulada** até agora e relaxa vizinhos | Achar o **menor caminho com pesos positivos** (menor soma de custos/distâncias) |

> [!IMPORTANT]
> Nas pastas das **Práticas 08 e 09** ([pratica 8 e 9](./pratica%208%20e%209/main.cpp)), todos os testes rodam juntos num único executável chamado **`pratica_8_9`** (que chama `graph()`, `network()` e `domino()` dentro do [main.cpp](./pratica%208%20e%209/main.cpp#L10-L18)).

### 1. Estrutura Básica do Grafo Direcionado (Prática 08 – Parte 1, Prob. 1)
- **Onde foi implementado:** [graph.cpp](./pratica%208%20e%209/graph.cpp#L7-L42)
- **Como explicar:** O grafo guarda `vector<list<pair<int, int>>> adj`, onde `adj[src]` é a lista de setas que saem do vértice `src`, e cada par `{dst, w}` guarda `{destino, peso}`:
  - **`edge(src, dst, w)`:** Faz `adj[src].push_back({dst, w})`.
  - **`degree(src)`:** Retorna quantas arestas saem de `src` (`adj[src].size()`).
  - **`neighbors(src)`:** Percorre `adj[src]` pegando só o destino `aresta.first` e monta uma `list<int>`.
  - **`weight(src, dst)`:** Procura `aresta.first == dst` em `adj[src]` e retorna o peso `aresta.second` (ou `-1` se não existir).

---

### 2. Testando se o Grafo é Conexo — `isConnected()` (Prática 08 – Parte 1, Prob. 2)
- **Onde foi implementado:** [graph.cpp](./pratica%208%20e%209/graph.cpp#L58-L92)
- **Como explicar:**
  1. Começa dando um grupo próprio para cada vértice (`grupo[i] = i`).
  2. Para cada aresta ligando `u` e `v` (ignorando a direção), junta os dois grupos: todo vértice `k` que pertencia ao `grupo_destino` (`grupo[v]`) passa a pertencer ao `grupo_origem` (`grupo[u]`).
  3. No final, se todos os vértices tiverem o mesmo número de grupo de `grupo[0]`, o grafo inteiro está conectado (`true`); se sobrar alguém com grupo diferente (como o `{3, 4, 5}` separado do `{0, 1, 2}` no `Graph3`), retorna `false`.

---

### 3. Roteadores Sobrecarregados e Dominó / Euler (Prática 08 – Parte 2)
- **`overloaded` em [network.cpp](./pratica%208%20e%209/network.cpp#L7-L29):**
  - **Como explicar:** Para cada roteador, somamos todo o tráfego que **entra** nele (`trafego_entrada[v] += traffic.weight(u, v)`) e toda a capacidade que **sai** dele (`capacidade_saida[u] += capacity.weight(u, v)`). Se `trafego_entrada[i] > capacidade_saida[i]`, ele recebe mais dados do que consegue escoar e está sobrecarregado!
  - **Por que dá `1 2 4`?**
    - Roteador `1`: entra `7`, só consegue enviar `3 + 3 = 6` (`7 > 6` → sobrecarregado!)
    - Roteador `2`: entra `2 + 4 = 6`, só consegue enviar `3` (`6 > 3` → sobrecarregado!)
    - Roteador `4`: entra `3 + 8 = 11`, só consegue enviar `4` (`11 > 4` → sobrecarregado!)
- **`is_euler` em [domino.cpp](./pratica%208%20e%209/domino.cpp#L17-L29):**
  - **Como explicar:** Só dá para enfileirar todas as peças de dominó (caminho/ciclo de Euler) se: (1) o grafo for conexo (`graph.isConnected()`) e (2) tiver **no máximo 2 vértices com grau ímpar** (as duas pontas da fileira do dominó). No `Pecas 1` há 2 graus ímpares (`Sim`); no `Pecas 2` há 4 graus ímpares (`Nao`).

---

### 4. Buscas DFS, BFS, Ciclos, Alcançabilidade e Dijkstra (Prática 09)
- **Onde foi implementado:** [graph.cpp](./pratica%208%20e%209/graph.cpp#L110-L252)

```mermaid
flowchart LR
    V0["0"] -->|"4"| V1["1"]
    V0 -->|"2"| V2["2"]
    V1 -->|"5"| V2
    V1 -->|"10"| V3["3"]
    V2 -->|"3"| V4["4"]
    V4 -->|"4"| V3
    V3 -->|"11"| V5["5"]
    V5 -->|"11"| V1
```

#### Como explicar cada método da Prática 09 (usando o `Graph1` acima como exemplo):
1. **`DFS` — Busca em Profundidade** ([graph.cpp](./pratica%208%20e%209/graph.cpp#L110-L120)):
   - Vai **fundo** até onde der usando recursão antes de voltar: marca `visited[src] = true`, coloca `src` em `result` e chama `DFS` no primeiro vizinho ainda não visitado (`0 → 1 → 2 → 4 → 3 → 5`).
2. **`BFS` — Busca em Largura** ([graph.cpp](./pratica%208%20e%209/graph.cpp#L136-L154)):
   - Visita **por camadas** (primeiro os vizinhos diretos, depois os vizinhos dos vizinhos) usando uma `queue<int> fila`. No `Graph1`: visita `0`, põe na fila `1, 2`, depois `3, 4`, depois `5` (`0 → 1 → 2 → 3 → 4 → 5`).
3. **`has_cycle` — Detecção de Ciclo com DFS** ([graph.cpp](./pratica%208%20e%209/graph.cpp#L172-L188)):
   - Marca `visited[src] = true` ao entrar no caminho atual. Se na descida encontrar um vizinho que **já está marcado como `true` nesse mesmo caminho** (como `5 → 1` no `Graph1`), achou um ciclo (`true`)!
   - **Detalhe crucial:** Ao terminar todos os vizinhos de `src` sem achar ciclo, desmarca `visited[src] = false` ao voltar. Isso evita falso positivo quando dois caminhos diferentes chegam no mesmo nó sem formar volta (como acontece no `Graph2`, que não tem ciclo: `no`).
4. **`reacheable(src, dst)` — Alcançabilidade com BFS** ([graph.cpp](./pratica%208%20e%209/graph.cpp#L190-L225)):
   - Faz uma BFS saindo de `src` respeitando o sentido das setas. Assim que tira `atual == dst` da fila, retorna `true` na hora. Se a fila esvaziar sem achar `dst` (ex.: `Reachable(5, 0)` no `Graph2`), retorna `false`.
5. **`dijkstra` — Menor Caminho (`SPF`)** ([graph.cpp](./pratica%208%20e%209/graph.cpp#L227-L252)):
   - Usa `set<pair<long, int>> fila` guardando `{distancia_acumulada, vertice}` (o `set` mantém o menor par sempre no início `fila.begin()`).
   - Sempre pega o vértice `u` de menor distância acumulada e tenta relaxar seus vizinhos `v`: se `dist[u] + peso < dist[v]`, atualiza a menor distância `dist[v]`, anota de onde veio (`prev[v] = u`) e reinsere no `set`.
   - No `Graph1`, para ir de `0` a `5`, ir por `0 → 1 → 3 → 5` custaria `4 + 10 + 11 = 25`, mas o Dijkstra descobre que `0 → 2 → 4 → 3 → 5` custa só `2 + 3 + 4 + 11 = 20`!

#### Saída completa esperada ao rodar `pratica_8_9`:
```text
*** Testando Grafo ***

Graph1 is connected? YES
...
Graph2 is connected? YES
...
Graph3 is connected? NO
...

Graph1: 
DFS(0): 0 1 2 4 3 5 
BFS(0): 0 1 2 3 4 5 
SPF(0, 5): 0 2 4 3 5 
Has cycle: yes
Reachable(0, 5): yes
Reachable(5, 0): no

Graph2: 
DFS(0): 0 1 2 3 4 5 6 7 8 
BFS(0): 0 1 7 2 8 3 5 4 6 
SPF(0, 5): 0 1 2 5 
Has cycle: no
Reachable(0, 5): yes
Reachable(5, 0): no
Reachable(4, 8): yes
Reachable(8, 4): no

Graph3: 
DFS(0): 0 1 2 
BFS(0): 0 1 2 
SPF(0, 5): 5 
Has cycle: no
Reachable(0, 5): no
Reachable(3, 5): yes
Reachable(1, 2): no

*** Testando Network ***

Sobrecarregados: 1 2 4 

*** Testando Domino ***

Pecas 1: Sim
Pecas 2: Nao
```
