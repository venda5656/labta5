
#include <iostream>
#include <cstring>
using namespace std;

#define INF 9999999
// кількість вершин графа
#define V 8

// матриця суміжності для графа з варіанту 4
// вершини: 1..8 → індекси 0..7
int G[V][V] = {
    // 1      2         3         4         5         6         7         8
    {INF,     2,        7,        5,        6,        INF,      10,       INF}, // 1
    {2,       INF,      INF,      INF,      6,        INF,      INF,      INF}, // 2
    {7,       INF,      INF,      7,        INF,      5,        9,        6   }, // 3
    {5,       INF,      7,        INF,      6,        4,        INF,      INF }, // 4
    {6,       6,        INF,      6,        INF,      3,        INF,      INF }, // 5
    {INF,     INF,      5,        4,        3,        INF,      INF,      1   }, // 6
    {10,      INF,      9,        INF,      INF,      INF,      INF,      6   }, // 7
    {INF,     INF,      6,        INF,      INF,      1,        6,        INF }  // 8
};

int main() {
    int no_edge; // кількість ребер у МКД

    // масив для позначення вибраних вершин
    int selected[V];
    memset(selected, false, sizeof(selected));

    // починаємо з вершини 0 (тобто 1 у вихідному графі)
    selected[0] = true;
    no_edge = 0;

    int x, y; // рядок і стовпець для ребра

    cout << "Edge : Weight" << endl;

    // у МКД завжди V-1 ребро
    while (no_edge < V - 1) {
        int min = INF;
        x = 0;
        y = 0;

        for (int i = 0; i < V; i++) {
            if (selected[i]) {
                for (int j = 0; j < V; j++) {
                    // вершина j ще не у дереві та існує ребро
                    if (!selected[j] && G[i][j] < INF) {
                        if (min > G[i][j]) {
                            min = G[i][j];
                            x = i;
                            y = j;
                        }
                    }
                }
            }
        }

        cout << x << " - " << y << " : " << G[x][y] << endl;
        selected[y] = true;
        no_edge++;
    }

    return 0;
}
