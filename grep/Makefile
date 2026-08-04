CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGET = s21_grep
SRC = s21_grep.c

all: s21_grep

s21_grep: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -rf $(TARGET)

re: clean all