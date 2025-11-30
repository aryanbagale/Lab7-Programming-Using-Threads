#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 20
#define NUM_THREADS 10

int matA[MAX][MAX];
int matB[MAX][MAX];

int matSumResult[MAX][MAX];
int matDiffResult[MAX][MAX];
int matProductResult[MAX][MAX];

/* Fill matrix with random values 1..10 */
void fillMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 10 + 1;
        }
    }
}

/* Print a MAX x MAX matrix */
void printMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/*
 * Worker thread:
 *  - Each thread is responsible for a contiguous block of rows.
 *  - For its rows, it computes:
 *      matSumResult  = matA + matB
 *      matDiffResult = matA - matB
 *      matProductResult = matA * matB  (matrix multiplication)
 */
void* worker(void *args) {
    int idx = *(int *)args;      // thread index 0..NUM_THREADS-1
    free(args);                  // free the malloc'ed index

    int rows_per_thread = MAX / NUM_THREADS;
    int start = idx * rows_per_thread;
    int end = (idx == NUM_THREADS - 1) ? MAX : start + rows_per_thread;

    for (int i = start; i < end; i++) {
        for (int j = 0; j < MAX; j++) {
            // sum and difference
            matSumResult[i][j]  = matA[i][j] + matB[i][j];
            matDiffResult[i][j] = matA[i][j] - matB[i][j];

            // product: dot product of row i of A and column j of B
            int sum = 0;
            for (int k = 0; k < MAX; k++) {
                sum += matA[i][k] * matB[k][j];
            }
            matProductResult[i][j] = sum;
        }
    }
    return NULL;
}

// Spawn 10 threads to compute sum, difference, and product in parallel.
int main(int argc, char *argv[]) {
    srand(time(0));  // Do Not Remove.

    // 1. Fill the matrices (matA and matB) with random values.
    fillMatrix(matA);
    fillMatrix(matB);

    // 2. Print the initial matrices.
    printf("Matrix A:\n");
    printMatrix(matA);
    printf("Matrix B:\n");
    printMatrix(matB);

    // 3. Create pthread_t objects for our 10 worker threads.
    pthread_t threads[NUM_THREADS];

    // 4. Create threads; each computes its portion of all three operations.
    for (int i = 0; i < NUM_THREADS; i++) {
        int *arg = malloc(sizeof(int));
        if (arg == NULL) {
            fprintf(stderr, "Failed to allocate memory for thread arg\n");
            exit(1);
        }
        *arg = i;  // thread index
        int rc = pthread_create(&threads[i], NULL, worker, arg);
        if (rc != 0) {
            fprintf(stderr, "Error: pthread_create failed with code %d\n", rc);
            free(arg);
            exit(1);
        }
    }

    // 5. Wait for all threads to finish.
    for (int i = 0; i < NUM_THREADS; i++) {
        int rc = pthread_join(threads[i], NULL);
        if (rc != 0) {
            fprintf(stderr, "Error: pthread_join failed with code %d\n", rc);
            exit(1);
        }
    }

    // 6. Print the results.
    printf("Results:\n");
    printf("Sum:\n");
    printMatrix(matSumResult);
    printf("Difference:\n");
    printMatrix(matDiffResult);
    printf("Product:\n");
    printMatrix(matProductResult);

    return 0;
}
