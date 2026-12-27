#include <iostream>
#include <vector>
#include <queue>
#include <cstdio>

using namespace std;

int n;
vector<vector<int>> grafo;

// realiza uma Busca em Largura (bfs) e retorna o no mais distante a partir de 'inicio'
// preenche os vetores de distancias e pais.
int bfs(int inicio, vector<int>& dist, vector<int>& pai) {
    dist.assign(n, -1);
    pai.assign(n, -1);
    
    queue<int> fila;
    fila.push(inicio);
    dist[inicio] = 0;
    
    int mais_longe = inicio;
    
    while (!fila.empty()) {
        int atual = fila.front();
        fila.pop();
        
        if (dist[atual] > dist[mais_longe]) {
            mais_longe = atual;
        }
        
        for (int vizinho : grafo[atual]) {
            if (dist[vizinho] == -1) {
                dist[vizinho] = dist[atual] + 1;
                pai[vizinho] = atual;
                fila.push(vizinho);
            }
        }
    }
    
    return mais_longe;
}

// conta a quantidade de nos a uma distancia especifica (dist_alvo), ignorando o caminho de volta (pai_bloqueado)
long long conta_folhas_na_ponta(int inicio, int pai_bloqueado, int dist_alvo) {
    queue<pair<int, int>> fila;
    fila.push({inicio, pai_bloqueado});
    
    int nivel = 0;
    
    while (!fila.empty()) {
        int tamanho_da_fila_agora = fila.size();
        
        if (nivel == dist_alvo) {
            return tamanho_da_fila_agora;
        }
        
        for (int i = 0; i < tamanho_da_fila_agora; i++) {
            int atual = fila.front().first;
            int de_onde_vim = fila.front().second;
            fila.pop();
            
            for (int vizinho : grafo[atual]) {
                if (vizinho != de_onde_vim) {
                    fila.push({vizinho, atual});
                }
            }
        }
        nivel++;
    }
    return 0;
}

int main() {
    // leitura da entrada
    if (scanf("%d", &n) != 1) return 0;
    
    grafo.resize(n);
    
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        u--; 
        v--; 
        grafo[u].push_back(v);
        grafo[v].push_back(u);
    }
    
    vector<int> dist;
    vector<int> pai;
    
    // encontra os dois extremos que formam o diametro da arvore
    int pontaA = bfs(0, dist, pai);
    int pontaB = bfs(pontaA, dist, pai);
    int diametro = dist[pontaB];
    
    // recupera o caminho tracado entre os dois extremos
    vector<int> caminho;
    int atual = pontaB;
    while (atual != -1) {
        caminho.push_back(atual);
        atual = pai[atual];
    }
    
    int tamanho_ciclo = diametro + 1;
    long long formas_possiveis = 0;
    
    // determina o centro e as combinacoes possiveis
    if (diametro % 2 != 0) {
        // arvores com diametro impar possuem 2 centros
        int centro1 = caminho[diametro / 2];
        int centro2 = caminho[diametro / 2 + 1];
        
        long long folhas_lado_1 = conta_folhas_na_ponta(centro1, centro2, diametro / 2);
        long long folhas_lado_2 = conta_folhas_na_ponta(centro2, centro1, diametro / 2);
        
        formas_possiveis = folhas_lado_1 * folhas_lado_2;
        
    } else {
        // arvores com diametro par possuem 1 centro
        int centro = caminho[diametro / 2];
        
        long long soma_total = 0;
        long long soma_quadrados = 0;
        
        for (int vizinho : grafo[centro]) {
            long long folhas_neste_galho = conta_folhas_na_ponta(vizinho, centro, (diametro / 2) - 1);
            soma_total += folhas_neste_galho;
            soma_quadrados += (folhas_neste_galho * folhas_neste_galho);
        }
        
        // combina as opcoes de vertices terminais de sub-arvores distintas
        formas_possiveis = (soma_total * soma_total - soma_quadrados) / 2;
    }
    
    // saida dos resultados
    printf("%d\n", tamanho_ciclo);
    printf("%lld\n", formas_possiveis);
    
    return 0;
}
