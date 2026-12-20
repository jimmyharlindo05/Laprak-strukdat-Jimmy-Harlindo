
#include "graph.h"
#include <queue>

void CreateGraph(Graph &G) {
    G.first = NULL;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;

    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }

    return NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) {
        return;
    }

    adrNode P = new ElmNode;

    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;

        while (Q->Next != NULL) {
            Q = Q->Next;
        }

        Q->Next = P;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL || N1 == N2) {
        return;
    }

    adrEdge P = N1->firstEdge;

    while (P != NULL) {
        if (P->Node == N2) {
            return;
        }
        P = P->Next;
    }

    adrEdge E1 = new ElmEdge;
    E1->Node = N2;
    E1->Next = NULL;

    if (N1->firstEdge == NULL) {
        N1->firstEdge = E1;
    } else {
        adrEdge Q = N1->firstEdge;

        while (Q->Next != NULL) {
            Q = Q->Next;
        }

        Q->Next = E1;
    }

    adrEdge E2 = new ElmEdge;
    E2->Node = N1;
    E2->Next = NULL;

    if (N2->firstEdge == NULL) {
        N2->firstEdge = E2;
    } else {
        adrEdge Q = N2->firstEdge;

        while (Q->Next != NULL) {
            Q = Q->Next;
        }

        Q->Next = E2;
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;

    cout << "\n===== INFORMASI GRAPH =====" << endl;

    while (P != NULL) {
        cout << "Node " << P->info << " : ";

        adrEdge E = P->firstEdge;

        while (E != NULL) {
            cout << E->Node->info;

            if (E->Next != NULL) {
                cout << " -> ";
            }

            E = E->Next;
        }

        cout << endl;
        P = P->Next;
    }
}

void DFS(adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }

    N->visited = 1;

    cout << N->info << " ";

    adrEdge E = N->firstEdge;

    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFS(E->Node);
        }

        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL) {
        cout << "Node tidak ditemukan!" << endl;
        return;
    }

    adrNode P = G.first;

    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }

    cout << "\n===== HASIL PENELUSURAN DFS =====" << endl;

    DFS(N);

    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) {
        cout << "Node tidak ditemukan!" << endl;
        return;
    }

    adrNode P = G.first;

    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }

    queue<adrNode> Q;

    cout << "\n===== HASIL PENELUSURAN BFS =====" << endl;

    N->visited = 1;
    Q.push(N);

    while (!Q.empty()) {

        adrNode X = Q.front();
        Q.pop();

        cout << X->info << " ";

        adrEdge E = X->firstEdge;

        while (E != NULL) {
            adrNode Y = E->Node;

            if (Y->visited == 0) {
                Y->visited = 1;
                Q.push(Y);
            }

            E = E->Next;
        }
    }

    cout << endl;
}
