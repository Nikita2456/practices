#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) {
	// Пытаемся открыть несуществующий файл
	int fd = open("file_unknown.txt", O_RDONLY);
	if (fd == -1) {
		int err = errno;
		// 1) Вывод значения errno и его номер
		printf("Errno = %d\n", err);

		// 2) Вывод сообщения из системного массива (через strerror)
		//    В задание сказано sys_errlist[], но этот массив устарел,
		//    strerror() является его современной заменой.
		printf("sys_errlist[%d] = %s\n", err, strerror(err));

		// 3) Использование perror()
		perror("open() failed");

		return err;
	}
	close(fd);
	return 0;
}
