/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    if (M == 32 && N == 32) {
        for (int row = 0; row < N; row += 8) {
            for (int col = 0; col < M; col += 8) {
                for (int i = row; i < row + 8; ++i) {
                    //A
                    int a0 = A[i][col];
                    int a1 = A[i][col + 1];
                    int a2 = A[i][col + 2];
                    int a3 = A[i][col + 3];
                    int a4 = A[i][col + 4];
                    int a5 = A[i][col + 5];
                    int a6 = A[i][col + 6];
                    int a7 = A[i][col + 7];

                    //B
                    B[col][i] = a0;
                    B[col + 1][i] = a1;
                    B[col + 2][i] = a2;
                    B[col + 3][i] = a3;
                    B[col + 4][i] = a4;
                    B[col + 5][i] = a5;
                    B[col + 6][i] = a6;
                    B[col + 7][i] = a7;
                }
            }
        }
        return;
    }

if (M == 64 && N == 64) {
    for (int row = 0; row < N; row += 8) {
        for (int col = 0; col < M; col += 8) {
            int a0, a1, a2, a3, a4, a5, a6, a7;

            // 1. 转置A的上半块，右上象限先暂存在B的上半块
            for (int i = row; i < row + 4; ++i) {
                a0 = A[i][col];
                a1 = A[i][col + 1];
                a2 = A[i][col + 2];
                a3 = A[i][col + 3];
                a4 = A[i][col + 4];
                a5 = A[i][col + 5];
                a6 = A[i][col + 6];
                a7 = A[i][col + 7];

                B[col][i]     = a0;
                B[col + 1][i] = a1;
                B[col + 2][i] = a2;
                B[col + 3][i] = a3;

                B[col][i + 4]     = a4;
                B[col + 1][i + 4] = a5;
                B[col + 2][i + 4] = a6;
                B[col + 3][i + 4] = a7;
            }

            // 2. 按B的行处理两个需要互换位置的象限
            for (int j = col; j < col + 4; ++j) {
                a0 = A[row + 4][j];
                a1 = A[row + 5][j];
                a2 = A[row + 6][j];
                a3 = A[row + 7][j];

                // 先取出暂存数据，再覆盖原位置
                a4 = B[j][row + 4];
                a5 = B[j][row + 5];
                a6 = B[j][row + 6];
                a7 = B[j][row + 7];

                B[j][row + 4] = a0;
                B[j][row + 5] = a1;
                B[j][row + 6] = a2;
                B[j][row + 7] = a3;

                B[j + 4][row]     = a4;
                B[j + 4][row + 1] = a5;
                B[j + 4][row + 2] = a6;
                B[j + 4][row + 3] = a7;
            }

            // 3. 转置右下象限
            for (int i = row + 4; i < row + 8; ++i) {
                a0 = A[i][col + 4];
                a1 = A[i][col + 5];
                a2 = A[i][col + 6];
                a3 = A[i][col + 7];

                B[col + 4][i] = a0;
                B[col + 5][i] = a1;
                B[col + 6][i] = a2;
                B[col + 7][i] = a3;
            }
        }
    }
    return;
}

   for (int row = 0; row < N; row += 17) {
    for (int col = 0; col < M; col += 17) {
        for (int i = row; i < row + 17 && i < N; ++i) {
            for (int j = col; j < col + 17 && j < M; ++j) {
                B[j][i] = A[i][j];
            }
        }
    }
}
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

