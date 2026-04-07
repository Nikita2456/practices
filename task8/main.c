#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define N 100

int A[N][N], B[N][N], C[N][N];
volatile sig_atomic_t first_sigint = 1;
int cur_i = 0, cur_j = 0, cur_k = 0;

void sigint_handler(int signo) {
    (void)signo;
    if (first_sigint) {
	printf("\n");
        printf("%d %d\n", cur_i + 1, cur_k + 1);
        printf("%d %d\n", cur_k + 1, cur_j + 1);
        printf("%d %d\n", cur_i + 1, cur_j + 1);
        fflush(stdout);
        first_sigint = 0;
        signal(SIGINT, SIG_DFL);
    }
}

void delay_ms(int ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    nanosleep(&ts, NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2 || (strcmp(argv[1], "--signal") != 0 && strcmp(argv[1], "--sigaction") != 0)) {
        fprintf(stderr, "Usage: %s --signal | --sigaction\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Инициализация матриц
    for (int i = 0; i < N; i++) {
        for (int k = 0; k < N; k++) {
            A[i][k] = i + 1;
            B[k][i] = k + 1;
        }
    }
    memset(C, 0, sizeof(C));

    if (strcmp(argv[1], "--signal") == 0) {
        if (signal(SIGINT, sigint_handler) == SIG_ERR) {
            perror("signal");
            exit(EXIT_FAILURE);
        }
    } else {
        struct sigaction sa;
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = sigint_handler;
        sa.sa_flags = SA_RESETHAND;
        if (sigaction(SIGINT, &sa, NULL) == -1) {
            perror("sigaction");
            exit(EXIT_FAILURE);
        }
    }

    // Перемножение матриц
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k = 0; k < N; k++) {
                cur_i = i;
                cur_j = j;
                cur_k = k;
                sum += A[i][k] * B[k][j];
                delay_ms(500);
            }
            C[i][j] = sum;
        }
    }
    return 0;
}
