#include <stdio.h>
#include <stdlib.h>

class Ordem {

private:
    int *v;
    int n;

    // ---------- MERGE SORT AUXILIAR ----------
    static void intercala(int p, int q, int r, int v[]) {
        int *w;
        w = (int*)malloc((r - p) * sizeof(int));
        int i = p, j = q;
        int k = 0;

        while (i < q && j < r) {
            if (v[i] <= v[j]) w[k++] = v[i++];
            else w[k++] = v[j++];
        }
        while (i < q) w[k++] = v[i++];
        while (j < r) w[k++] = v[j++];

        for (i = p; i < r; ++i) v[i] = w[i - p];

        free(w);
    }

    // ---------- QUICK SORT AUXILIAR ----------
    static int separa(int v[], int p, int r) {
        int c = v[r]; // pivô
        int t, j = p;

        for (int k = p; k < r; ++k)
            if (v[k] <= c) {
                t = v[j];
                v[j] = v[k];
                v[k] = t;
                ++j;
            }

        t = v[j];
        v[j] = v[r];
        v[r] = t;

        return j;
    }

public:

    Ordem(int tam) {
        n = tam;
        v = (int*) malloc(n * sizeof(int));
    }

    ~Ordem() {
        free(v);
    }

    void ler() {
        for (int i = 0; i < n; i++) {
            scanf("%d", &v[i]);
        }
    }

    void mostrar() {
        for (int i = 0; i < n; i++) {
            printf("%d ", v[i]);
        }
        printf("\n");
    }

    // ---------- BUBBLE SORT ----------
    void BubbleSort() {
        int i, fim, aux;
        for (fim = n-1; fim > 0; --fim)
            for (i = 0; i < fim; ++i)
                if (v[i] > v[i+1]) {
                    aux = v[i];
                    v[i] = v[i+1];
                    v[i+1] = aux;
                }
    }

    // ---------- INSERTION SORT ----------
    void insertionSort() {
        int i, j, x;
        for (i = 1; i < n; i++) {
            x = v[i];
            j = i - 1;
            while (j >= 0 && v[j] > x) {
                v[j+1] = v[j];
                j--;
            }
            v[j+1] = x;
        }
    }

    // ---------- SELECTION SORT ----------
    void selectionsort() {
        for (int i = 0; i < n - 1; ++i) {
            int min = i;
            for (int j = i + 1; j < n; ++j)
                if (v[j] < v[min])
                    min = j;

            int x = v[i];
            v[i] = v[min];
            v[min] = x;
        }
    }

    // ---------- MERGE SORT ----------
    void mergesort(int p, int r) {
        if (p < r - 1) {
            int q = (p + r) / 2;
            mergesort(p, q);
            mergesort(q, r);
            intercala(p, q, r, v);
        }
    }

    // ---------- QUICK SORT ----------
    void quicksort(int p, int r) {
        if (p < r) {
            int j = separa(v, p, r);
            quicksort(p, j - 1);
            quicksort(j + 1, r);
        }
    }
};


int main() {
    int n, op;

    printf("Digite o tamanho do vetor: ");
    scanf("%d", &n);

    Ordem O(n);

    printf("Digite os elementos:\n");
    O.ler();

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Mostrar vetor\n");
        printf("2 - Bubble Sort\n");
        printf("3 - Insertion Sort\n");
        printf("4 - Selection Sort\n");
        printf("5 - Merge Sort\n");
        printf("6 - Quick Sort\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);

        switch (op) {
            case 1:
                O.mostrar();
                break;

            case 2:
                O.BubbleSort();
                O.mostrar();
                break;

            case 3:
                O.insertionSort();
                O.mostrar();
                break;

            case 4:
                O.selectionsort();
                O.mostrar();
                break;

            case 5:
                O.mergesort(0, n);
                O.mostrar();
                break;

            case 6:
                O.quicksort(0, n - 1);
                O.mostrar();
                break;
        }
        system("pause");

        system("cls");
        
    } while (op != 0);

    return 0;
}
