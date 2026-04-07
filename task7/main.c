#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    	if (argc != 2) {
        	fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        	return 1;
    	}

    	// Открываем общий файл на чтение
    	FILE *shared = fopen(argv[1], "r");
    	if (!shared) {
        	perror("fopen shared");
        	return 1;
    	}

    	pid_t pid = fork();
    	if (pid < 0) {
        	perror("fork");
        	fclose(shared);
        	return 1;
    	}

    	if (pid == 0) {
        	// Дочерний процесс
        	FILE *child_out = fopen("child_copy", "w");
        	if (!child_out) {
            		perror("fopen child_copy");
            		fclose(shared);
            		return 1;
        	}

        	// Перемещаем указатель в начало
        	rewind(shared);

        	int ch;
        	while ((ch = fgetc(shared)) != EOF) {
            		fputc(ch, child_out);
        	}
        	fclose(child_out);
        	fclose(shared);
        	exit(0);
    	} else {
        	// Родительский процесс
        	FILE *parent_out = fopen("parent_copy", "w");
        	if (!parent_out) {
            		perror("fopen parent_copy");
            		fclose(shared);
            		return 1;
        	}

        	rewind(shared);

        	int ch;
        	while ((ch = fgetc(shared)) != EOF) {
            		fputc(ch, parent_out);
        	}
        	fclose(parent_out);
        	fclose(shared);

        	// Ждём завершения дочернего процесса
        	wait(NULL);

        	// Выводим содержимое файлов в stdout
        	printf("Parent:\n");
        	FILE *pf = fopen("parent_copy", "r");
        	if (pf) {
			while ((ch = fgetc(pf)) != EOF)
				putchar(ch);
			fclose(pf);
        	}
        	printf("\nChild:\n");
        	FILE *cf = fopen("child_copy", "r");
        	if (cf) {
            		while ((ch = fgetc(cf)) != EOF)
                		putchar(ch);
            		fclose(cf);
        	}
        	printf("\n");
    	}
	return 0;
}
