#!/bin/bash

# Создаём папки task1 ... task10
for i in {1..10}; do
	dir="task$i"
	mkdir -p "$dir"
	# Создаём пустой main.c с минимальным шаблоном
	cat > "$dir/main.c" << 'EOF'
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    return 0;
}
EOF

	# Создаём Makefile
	cat > "$dir/Makefile" << EOF
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = task$i
SRCS = main.c
OBJS = \$(SRCS:.c=.o)

all: \$(TARGET)

\$(TARGET): \$(OBJS)
	\$(CC) \$(CFLAGS) -o \$@ \$^

%.o: %.c
	\$(CC) \$(CFLAGS) -c \$< -o \$@

clean:
	rm -f \$(TARGET) \$(OBJS)

EOF

	echo "Создана папка $dir с Makefile и main.c"
done
echo "Готово. Все 10 папок созданы."
