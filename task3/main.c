#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Определяем тип функции сравнения
typedef int (*cmp_func)(const char *, const char *);

// Сравнение по байтам (обычный strcmp)
int cmp_plain(const char *a, const char *b) {
    	return strcmp(a, b);
}

// Лексикографическое без учёта регистра (сравниваем строчные буквы)
int cmp_lex(const char *a, const char *b) {
    	while (*a && *b) {
        	char ca = tolower((unsigned char)*a);
        	char cb = tolower((unsigned char)*b);
        	if (ca != cb) return ca - cb;
		a++; b++;
    	}
    	return (unsigned char)*a - (unsigned char)*b;
}

// Обратный plain
int cmp_rplain(const char *a, const char *b) {
    	return -cmp_plain(a, b);
}

// Обратный lex
int cmp_rlex(const char *a, const char *b) {
    	return -cmp_lex(a, b);
}

// Проверка, является ли строка пустой (не содержит видимых символов)
int is_empty_line(const char *s) {
    	while (*s) {
        	if (!isspace((unsigned char)*s))
			return 0;
		s++;
    	}
    	return 1;
}

int main(int argc, char *argv[]) {
    	if (argc != 4) {
        	fprintf(stderr, "Usage: %s <input_file> <output_file> <plain|lex|rplain|rlex>\n", argv[0]);
        	return 1;
    	}

    	const char *infile = argv[1];
    	const char *outfile = argv[2];
    	const char *mode = argv[3];

    	// Выбор функции сравнения
    	cmp_func cmp = NULL;
    	if (strcmp(mode, "plain") == 0) cmp = cmp_plain;
    	else if (strcmp(mode, "lex") == 0) cmp = cmp_lex;
    	else if (strcmp(mode, "rplain") == 0) cmp = cmp_rplain;
    	else if (strcmp(mode, "rlex") == 0) cmp = cmp_rlex;
    	else {
        	fprintf(stderr, "Invalid sort mode: %s\n", mode);
        	return 1;
    	}

    	// Чтение входного файла
    	FILE *f = fopen(infile, "r");
    	if (!f) {
        	perror("fopen input");
        	return 1;
    	}

    	char **lines = NULL;
    	size_t count = 0;
    	char *line = NULL;
    	size_t line_cap = 0;

    	// Читаем все строки, отбрасывая пустые
    	while (getline(&line, &line_cap, f) != -1) {
        	// Удаляем trailing newline, если есть
        	size_t len = strlen(line);
        	if (len > 0 && line[len-1] == '\n')
			line[len-1] = '\0';

        	if (!is_empty_line(line)) {
            		// Сохраняем копию строки
            		char *copy = strdup(line);
            		if (!copy) {
                		perror("strdup");
                		fclose(f);
                		free(line);
                		return 1;
            		}
            		lines = realloc(lines, (count+1) * sizeof(char*));
            		lines[count++] = copy;
        	}
    	}
    	free(line);
    	fclose(f);

    	// Сортировка (пузырьковая для простоты, но можно qsort)
    	for (size_t i = 0; i < count; i++) {
        	for (size_t j = i+1; j < count; j++) {
            		if (cmp(lines[i], lines[j]) > 0) {
                		char *tmp = lines[i];
                		lines[i] = lines[j];
                		lines[j] = tmp;
            		}
        	}
    	}

    	// Запись в выходной файл
    	FILE *out = fopen(outfile, "w");
    	if (!out) {
        	perror("fopen output");
        	return 1;
    	}
    	for (size_t i = 0; i < count; i++) {
        	fprintf(out, "%s\n", lines[i]);
        	free(lines[i]);
    	}
    	free(lines);
    	fclose(out);

    	return 0;
}	
