#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

typedef struct {
    int *arr;
    size_t len;
} sort_task_t;

static int cmp_int(const void *a, const void *b) {
    return *(int*)a - *(int*)b;
}

static void *thread_sort(void *arg) {
    sort_task_t *task = (sort_task_t*)arg;
    qsort(task->arr, task->len, sizeof(int), cmp_int);
    return NULL;
}

static void merge(int *arr, size_t left, size_t mid, size_t right, int *tmp) {
    size_t i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (arr[i] <= arr[j])
            tmp[k++] = arr[i++];
        else
            tmp[k++] = arr[j++];
    }
    while (i < mid) tmp[k++] = arr[i++];
    while (j < right) tmp[k++] = arr[j++];
    for (size_t idx = left; idx < right; ++idx)
        arr[idx] = tmp[idx];
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <num_threads>\n", argv[0]);
        return 1;
    }
    int num_threads = atoi(argv[1]);
    if (num_threads <= 0) {
        fprintf(stderr, "Invalid number of threads\n");
        return 1;
    }

    int *arr = NULL;
    size_t capacity = 0, size = 0;
    int val;
    while (scanf("%d", &val) == 1) {
        if (size == capacity) {
            capacity = capacity ? capacity * 2 : 16;
            arr = realloc(arr, capacity * sizeof(int));
            if (!arr) {
                perror("realloc");
                return 1;
            }
        }
        arr[size++] = val;
    }

    if (size == 0) {
        free(arr);
        return 0;
    }

    if (num_threads > (int)size) num_threads = (int)size;

    size_t chunk_size = size / num_threads;
    size_t remainder = size % num_threads;

    pthread_t *threads = malloc(num_threads * sizeof(pthread_t));
    sort_task_t *tasks = malloc(num_threads * sizeof(sort_task_t));
    size_t offset = 0;
    for (int i = 0; i < num_threads; ++i) {
        size_t len = chunk_size + (i < (int)remainder ? 1 : 0);
        tasks[i].arr = arr + offset;
        tasks[i].len = len;
        pthread_create(&threads[i], NULL, thread_sort, &tasks[i]);
        offset += len;
    }

    for (int i = 0; i < num_threads; ++i) {
        pthread_join(threads[i], NULL);
    }

    int *tmp = malloc(size * sizeof(int));
    if (!tmp) {
        perror("malloc");
        free(arr);
        free(threads);
        free(tasks);
        return 1;
    }

    // Многократное слияние блоков
    size_t step = 1;
    while (step < (size_t)num_threads) {
        // Вычисляем границы блоков
        size_t *boundaries = malloc((num_threads + 1) * sizeof(size_t));
        boundaries[0] = 0;
        for (int i = 0; i < num_threads; ++i) {
            boundaries[i+1] = boundaries[i] + tasks[i].len;
        }
        for (int i = 0; i < num_threads; i += 2 * (int)step) {
            size_t left = boundaries[i];
            size_t mid = boundaries[(i + (int)step < num_threads) ? i + (int)step : num_threads];
            size_t right = boundaries[(i + 2*(int)step < num_threads) ? i + 2*(int)step : num_threads];
            if (mid < right) {
                merge(arr, left, mid, right, tmp);
            }
        }
        free(boundaries);
        step *= 2;
    }

    for (size_t i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(tmp);
    free(arr);
    free(threads);
    free(tasks);
    return 0;
}
