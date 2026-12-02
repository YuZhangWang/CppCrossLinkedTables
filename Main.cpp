/*
 * @author: YuZhangWang
 * @date: 2022-06-18 15:46:13
 * @link: https://yuzhang.wang/
 */

#include <iostream>

using namespace std;
#define MAX 100

typedef struct ArcNode
{
    int Tailvex, Headvex;
    int Info;
    ArcNode *Tlink, *Hlink;
} ArcNode;

typedef struct Box
{
    char Data;
    ArcNode *Firstin, *Firstout;
} Box;

class OrthogonalListGraph
{
    Box Xlist[MAX];
    int N, E;

public:
    int Locatex(char X);

    void Create(int M, int K);

    int Indegree(char X);

    int Outdegree(char X);

    void Addarc(char U, char V, int W);
};

int OrthogonalListGraph::Locatex(char X)
{
    for (int I = 0; I < N; I++)
    {
        if (X == Xlist[I].Data)
        {
            return I;
        }
    }
    return -1;
}

void OrthogonalListGraph::Create(int M, int K)
{
    for (int I = 0; I < M; I++)
    {
        cin >> Xlist[I].Data;
        Xlist[I].Firstin = Xlist[I].Firstout = NULL;
    }
    N = M;
    E = K;
    char U, V;
    int T, H, W;
    ArcNode* P;

    for (int I = 0; I < K; I++)
    {
        cin >> U >> V >> W;
        T = Locatex(U);
        H = Locatex(V);
        P = new ArcNode;
        P->Tailvex = T;
        P->Headvex = H;
        P->Info = W;
        P->Tlink = Xlist[T].Firstout;
        Xlist[T].Firstout = P;
        P->Hlink = Xlist[H].Firstin;
        Xlist[H].Firstin = P;
    }
}

int OrthogonalListGraph::Outdegree(char X)
{
    int T = Locatex(X);
    int Count = 0;
    ArcNode* P = Xlist[T].Firstout;
    while (P)
    {
        Count++;
        P = P->Tlink;
    }
    return Count;
}

int OrthogonalListGraph::Indegree(char X)
{
    int H = Locatex(X);
    int Count = 0;
    ArcNode* P = Xlist[H].Firstin;
    while (P)
    {
        Count++;
        P = P->Hlink;
    }
    return Count;
}

void OrthogonalListGraph::Addarc(char U, char V, int W)
{
    int T = Locatex(U), H = Locatex(V);
    ArcNode* P;
    if (T == -1)
    {
        Xlist[N].Data = U;
        Xlist[N].Firstin = Xlist[N].Firstout = NULL;
        T = N;
        N++;
    }

    if (H == -1)
    {
        Xlist[N].Data = V;
        Xlist[N].Firstin = Xlist[N].Firstout = NULL;
        H = N;
        N++;
    }
    P = new ArcNode;
    P->Tailvex = T;
    P->Headvex = H;
    P->Info = W;
    P->Tlink = Xlist[T].Firstout;
    Xlist[T].Firstout = P;
    P->Hlink = Xlist[H].Firstin;
    Xlist[H].Firstin = P;
    E++;
}

int main()
{
    OrthogonalListGraph G;
    G.Create(5, 10);
    cout << G.Indegree('e') << endl;
    cout << G.Outdegree('e') << endl;
    return 0;
}
