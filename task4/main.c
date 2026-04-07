#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>

static const char *valid_elbrus[] = {"1c+", "2c+", "2c3", "4c", "8c", "16c", NULL};

int check_elbrus(const char *val) {
	for (int i = 0; valid_elbrus[i] != NULL; i++) {
        	if (strcmp(valid_elbrus[i], val) == 0) return 1;
    	}
    	return 0;
}

int main(int argc, char **argv) {
    	int c;
    	int opt_m = 0, opt_c = 0, opt_s = 0, opt_t = 0;

    	struct option long_options[] = {
        	{"elbrus", required_argument, 0, 0},
        	{0, 0, 0, 0}
    	};
    	int option_index = 0;

    	char short_list[5] = {0}; // максимум 4 буквы + \0
    	int short_cnt = 0;
    	char **long_vals = NULL;
    	int long_cnt = 0;
    	char **non_opts = NULL;
    	int non_cnt = 0;

    	while (1) {
        	c = getopt_long(argc, argv, "mcst", long_options, &option_index);
        	if (c == -1) break;

        	if (c == 0) {
            		if (strcmp(long_options[option_index].name, "elbrus") == 0) {
                		if (!check_elbrus(optarg)) {
                    			fprintf(stderr, "Incorrect option: 'elbrus=%s'\n", optarg);
                    			return 1;
                		}
                		long_vals = realloc(long_vals, (long_cnt + 1) * sizeof(char*));
                		long_vals[long_cnt] = malloc(strlen(optarg) + 1);
                		strcpy(long_vals[long_cnt], optarg);
                		long_cnt++;
            		}
            		continue;
        	}

        	switch (c) {
            		case 'm': opt_m = 1; break;
            		case 'c': opt_c = 1; break;
            		case 's': opt_s = 1; break;
            		case 't': opt_t = 1; break;
            		case '?':
                		// любая неизвестная опция уже сохранена в argv[optind-1]
                		fprintf(stderr, "Incorrect option: '%s'\n", argv[optind-1]);
                		return 1;
            		default:
                		fprintf(stderr, "Incorrect option: unknown\n");
                		return 1;
        	}
    	}

    	// собираем короткие опции в строку в порядке m, c, s, t
    	if (opt_m) short_list[short_cnt++] = 'm';
    	if (opt_c) short_list[short_cnt++] = 'c';
    	if (opt_s) short_list[short_cnt++] = 's';
    	if (opt_t) short_list[short_cnt++] = 't';
    	short_list[short_cnt] = '\0';

    	// не-опции
    	for (int i = optind; i < argc; i++) {
        	non_opts = realloc(non_opts, (non_cnt + 1) * sizeof(char*));
        	non_opts[non_cnt] = malloc(strlen(argv[i]) + 1);
        	strcpy(non_opts[non_cnt], argv[i]);
        	non_cnt++;
    	}

    	// вывод
    	printf("Short options:");
    	for (int i = 0; i < short_cnt; i++) {
        	printf(" '%c'", short_list[i]);
    	}
    	printf("\n");

    	printf("Long options:");
    	for (int i = 0; i < long_cnt; i++) {
        	printf(" 'elbrus=%s'", long_vals[i]);
    	}
    	printf("\n");

    	printf("Non options:");
    	for (int i = 0; i < non_cnt; i++) {
        	printf(" '%s'", non_opts[i]);
    	}
    	printf("\n");

    	// освобождение памяти
    	for (int i = 0; i < long_cnt; i++) free(long_vals[i]);
    	free(long_vals);
    	for (int i = 0; i < non_cnt; i++) free(non_opts[i]);
    	free(non_opts);

    	return 0;
}
