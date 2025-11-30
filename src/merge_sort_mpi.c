#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int L[n1], R[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void merge_sort(int arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (argc < 2) return 1;

    if (rank == 0) {
        FILE *f = fopen(argv[1], "r");
        int *arr = malloc(500000 * sizeof(int));
        int n = 0;
        while (fscanf(f, "%d", &arr[n]) != EOF) n++;
        fclose(f);

        double start = MPI_Wtime();
        merge_sort(arr, 0, n - 1);
        double end = MPI_Wtime();

        printf("MPI Time (single process): %f sec\n", end - start);
        free(arr);
    }

    MPI_Finalize();
    return 0;
}
