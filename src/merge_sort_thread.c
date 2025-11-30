#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int *arr;
    int l, r;
} ThreadData;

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

void *threaded_merge_sort(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int l = data->l, r = data->r;

    if (l >= r) return NULL;

    int m = (l + r) / 2;

    ThreadData left = {data->arr, l, m};
    ThreadData right = {data->arr, m + 1, r};

    pthread_t t1, t2;
    pthread_create(&t1, NULL, threaded_merge_sort, &left);
    pthread_create(&t2, NULL, threaded_merge_sort, &right);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    merge(data->arr, l, m, r);
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 2) return 1;

    FILE *f = fopen(argv[1], "r");
    if (!f) return 1;

    int *arr = malloc(500000 * sizeof(int));
    int n = 0;
    while (fscanf(f, "%d", &arr[n]) != EOF) n++;
    fclose(f);

    ThreadData data = {arr, 0, n - 1};

    clock_t start = clock();
    threaded_merge_sort(&data);
    clock_t end = clock();

    printf("Pthread Time: %f sec\n", (double)(end - start) / CLOCKS_PER_SEC);
    free(arr);
    return 0;
}
