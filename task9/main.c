#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    	char buffer[4096];

    	// Читаем одну строку (до перевода строки)
    	if (!fgets(buffer, sizeof(buffer), stdin)) {
        	return 0;
	}

    	// Парсим числа из строки
    	int *arr = NULL;
    	size_t capacity = 0, size = 0;
    	char *token = strtok(buffer, " \n");
    	while (token) {
        	int val = atoi(token);
        	if (size == capacity) {
            		capacity = capacity ? capacity * 2 : 16;
            		arr = realloc(arr, capacity * sizeof(int));
            		if (!arr) {
                		perror("realloc");
                		return 1;
            		}
        	}
        	arr[size++] = val;
        	token = strtok(NULL, " \n");
    	}

    	if (size == 0) {
        	free(arr);
        	return 0;
    	}

    	// Поиск лучшей возрастающей последовательности
    	size_t best_start = 0, best_len = 0;
    	long long best_sum = 0;
    	size_t cur_start = 0, cur_len = 1;
    	long long cur_sum = arr[0];

    	for (size_t i = 1; i < size; ++i) {
        	if (arr[i] > arr[i-1]) {
            		cur_len++;
            		cur_sum += arr[i];
        	} else {
            		if (cur_len > best_len || (cur_len == best_len && cur_sum > best_sum)) {
                		best_start = cur_start;
                		best_len = cur_len;
                		best_sum = cur_sum;
            		}
            		cur_start = i;
            		cur_len = 1;
            		cur_sum = arr[i];
        	}
    	}
    	if (cur_len > best_len || (cur_len == best_len && cur_sum > best_sum)) {
        	best_start = cur_start;
        	best_len = cur_len;
        	best_sum = cur_sum;
    	}

    	// Вывод
    	for (size_t i = best_start; i < best_start + best_len; ++i) {
        	printf("%d ", arr[i]);
    	}
    	printf("\n");

    	free(arr);
    	return 0;
}
