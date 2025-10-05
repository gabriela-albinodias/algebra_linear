#include <stdio.h>

#define MAX 4

// ============================================================
void imprimeMatriz(int n, int M[MAX][MAX]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%6d ", M[i][j]);
        printf("\n");
    }
}

// ============================================================
void multiplicaMatrizes(int n, int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            C[i][j] = 0;
            for (int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];
        }
}

// ============================================================
int determinante(int n, int mat[MAX][MAX]) {
    if (n == 1) return mat[0][0];
    if (n == 2) return mat[0][0]*mat[1][1] - mat[0][1]*mat[1][0];

    int det = 0;
    int submat[MAX][MAX];

    for (int col = 0; col < n; col++) {
        int subi = 0;
        for (int i = 1; i < n; i++) {
            int subj = 0;
            for (int j = 0; j < n; j++) {
                if (j == col) continue;
                submat[subi][subj] = mat[i][j];
                subj++;
            }
            subi++;
        }
        // (-1)^(linha+coluna) calculado automaticamente
        int sinal = (col % 2 == 0) ? 1 : -1;
        det += sinal * mat[0][col] * determinante(n - 1, submat);
    }
    return det;
}

// ============================================================
void cramer(int n, int A[MAX][MAX], int B[MAX]) {
    int detA = determinante(n, A);
    if (detA == 0) {
        printf("\nSistema sem solução unica (det(A)=0).\n");
        return;
    }

    printf("\nDeterminante da matriz A = %d\n", detA);

    for (int k = 0; k < n; k++) {
        int temp[MAX][MAX];

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                temp[i][j] = A[i][j];

        for (int i = 0; i < n; i++)
            temp[i][k] = B[i];

        int detK = determinante(n, temp);
        double xk = (double) detK / detA;

        printf("x%d = %.2f\n", k + 1, xk);
    }
}

// ============================================================
int main() {
    int opcao;

    do {
        printf("\n===================== MENU =====================\n");
        printf("1 - Multiplicar matrizes (2x2, 3x3 ou 4x4)\n");
        printf("2 - Resolver sistema linear (Cramer, 3x3 ou 4x4)\n");
        printf("0 - Sair\n");
        printf("\n================================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            int n, A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
            printf("\nDigite a ordem da matriz (2, 3 ou 4): ");
            scanf("%d", &n);

            if (n < 2 || n > 4) {
                printf("Ordem invalida!\n");
                continue;
            }

            printf("Digite os elementos da matriz A:\n");
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    scanf("%d", &A[i][j]);

            printf("Digite os elementos da matriz B:\n");
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    scanf("%d", &B[i][j]);

            multiplicaMatrizes(n, A, B, C);

            printf("\nResultado (A x B):\n");
            imprimeMatriz(n, C);
        }

        else if (opcao == 2) {
            int n, A[MAX][MAX], B[MAX];
            printf("\nDigite o numero de variaveis (3 ou 4): ");
            scanf("%d", &n);

            if (n < 3 || n > 4) {
                printf("Numero invalido!\n");
                continue;
            }

            printf("Digite os coeficientes da matriz A (%dx%d):\n", n, n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    scanf("%d", &A[i][j]);

            printf("Digite os termos independentes (B):\n");
            for (int i = 0; i < n; i++)
                scanf("%d", &B[i]);

            cramer(n, A, B);
        }

        else if (opcao == 0) {
            printf("Encerrando o programa...\n");
        }

        else {
            printf("Opção invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}
