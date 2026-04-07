#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/stat.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <fifo_path>\n", argv[0]);
        return 1;
    }

    const char *fifo_path = argv[1];
    pid_t my_pid = getpid();

    // Открываем FIFO на чтение
    int fd_read = open(fifo_path, O_RDONLY | O_NONBLOCK);
    if (fd_read == -1) {
        perror("open read");
        return 1;
    }

    // Открываем FIFO на запись
    int fd_write = open(fifo_path, O_WRONLY);
    if (fd_write == -1) {
        perror("open write");
        close(fd_read);
        return 1;
    }

    // Снимаем флаг nonblock с чтения
    int flags = fcntl(fd_read, F_GETFL, 0);
    fcntl(fd_read, F_SETFL, flags & ~O_NONBLOCK);

    printf("Chat started (PID %d). Type 'exit' to quit.\n", my_pid);
    fflush(stdout);

    fd_set read_fds;
    char buf[BUFSIZE];
    int running = 1;

    while (running) {
        FD_ZERO(&read_fds);
        FD_SET(STDIN_FILENO, &read_fds);
        FD_SET(fd_read, &read_fds);
        int max_fd = (STDIN_FILENO > fd_read) ? STDIN_FILENO : fd_read;

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            break;
        }

        // Ввод с клавиатуры -> отправка
        if (FD_ISSET(STDIN_FILENO, &read_fds)) {
            if (fgets(buf, BUFSIZE, stdin) == NULL) break;
            size_t len = strlen(buf);
            if (len > 0 && buf[len-1] == '\n') buf[len-1] = '\0';

            if (strcmp(buf, "exit") == 0) {
                running = 0;
                continue;
            }

            char out_buf[BUFSIZE + 32];
            snprintf(out_buf, sizeof(out_buf), "%d: %s\n", my_pid, buf);
            write(fd_write, out_buf, strlen(out_buf));
        }

        // Чтение из FIFO -> приём
        if (FD_ISSET(fd_read, &read_fds)) {
            ssize_t n = read(fd_read, buf, BUFSIZE - 1);
            if (n <= 0) continue;
            buf[n] = '\0';

            // Парсим отправителя
            char *colon = strchr(buf, ':');
            if (colon) {
                *colon = '\0';
                pid_t sender = atoi(buf);
                char *msg = colon + 1;
                while (*msg == ' ') msg++;
                // убираем перевод строки
                size_t mlen = strlen(msg);
                if (mlen > 0 && msg[mlen-1] == '\n') msg[mlen-1] = '\0';

                if (sender != my_pid) {
                    printf("%s\n", msg);
                    fflush(stdout);
                }
            }
        }
    }

    close(fd_read);
    close(fd_write);
    return 0;
}
