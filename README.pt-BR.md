> 🇺🇸 **English:** [Read this README in English](README.md)

# Diâmetro de Árvore e Contagem de Ciclos Máximos (TP1 - Na Tora)

Trabalho Prático 1 desenvolvido para a disciplina de **Algoritmos I** do Departamento de Ciência da Computação da **Universidade Federal de Minas Gerais (DCC/UFMG)**.

---

## 📌 Visão Geral do Projeto

O campus é modelado como uma **árvore** com $N$ vértices (prédios) e $N - 1$ arestas bidirecionais (caminhos oficiais), garantindo que existe um único caminho simples entre qualquer par de vértices.

Ao adicionar exatamente uma nova aresta entre dois prédios existentes, forma-se um ciclo simples único cujo comprimento (número de prédios/arestas no ciclo) é igual à distância entre esses dois vértices na árvore somada a $1$. O programa calcula:

1. **Comprimento do maior ciclo possível** ($\text{diâmetro} + 1$).
2. **Quantidade de maneiras distintas** de escolher o par de prédios para conectar e formar um ciclo de tamanho máximo.

---

## 🏗️ Estratégia e Decisões de Implementação

A solução explora propriedades estruturais de **diâmetro e centro de árvores** utilizando exclusivamente **Busca em Largura (BFS)**:

1. **Cálculo do Diâmetro em Duas BFS (`bfs`):**
   - Executa uma primeira BFS a partir de um vértice arbitrário (`0`) para localizar um extremo do diâmetro (`pontaA`).
   - Executa uma segunda BFS a partir de `pontaA` para encontrar o extremo oposto (`pontaB`), obtendo o comprimento do diâmetro $D$ e o vetor de predecessores (`pai`) para reconstruir o caminho diametral.
   - O tamanho do maior ciclo é diretamente $D + 1$.

2. **Contagem de Pares Diametrais pelo Centro da Árvore (`conta_folhas_na_ponta`):**
   - **Diâmetro ímpar ($D = 2r + 1$):** a árvore possui **dois centros** adjacentes (`centro1` e `centro2`). Todo caminho de comprimento $D$ cruza a aresta entre eles, ligando um vértice a distância $r$ de `centro1` (do seu lado) a um vértice a distância $r$ de `centro2` (do lado oposto). O número de pares é o produto $c_1 \cdot c_2$.
   - **Diâmetro par ($D = 2r$):** a árvore possui **um único centro** (`centro`). Todo caminho de comprimento $D$ liga dois vértices a distância $r$ do centro pertencentes a subárvores distintas ligadas a `centro`. Se $c_i$ é a quantidade de nós nessa profundidade na $i$-ésima subárvore, o total de pares é:

$$\frac{\left(\sum_i c_i\right)^2 - \sum_i c_i^2}{2}$$

3. **Entrada/Saída e Tipos:**
   - Uso de `scanf`/`printf` para lidar com eficiência com até $N \le 10^6$ vértices dentro do limite de 2 segundos.
   - Uso de `long long` para a contagem de combinações, evitando *overflow* em árvores com muitos extremos diametrais (como grafos estrela).

---

## ⏱️ Análise de Complexidade

* **Tempo:** $O(N)$, pois realiza duas buscas em largura completas e uma travessia adicional particionada a partir do(s) centro(s), visitando cada vértice e aresta um número constante de vezes.
* **Espaço:** $O(N)$, correspondente à lista de adjacência da árvore e aos vetores auxiliares de distância, predecessores e fila da BFS.

---

## 🚀 Compilação e Execução

```bash
# Compilar com g++ (C++17)
g++ -O2 -std=c++17 tp1.cpp -o tp1

# Ou via Makefile
make

# Executar redirecionando a entrada padrão
./tp1 < entrada.txt
```

### Exemplo

**Entrada:**
```text
5
1 2
2 3
1 4
1 5
```

**Saída:**
```text
4
2
```
