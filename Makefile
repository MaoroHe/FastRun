CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -MMD -MP
SRC = main.c cli.c detector.c run.c utils.c
OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)
TARGET = fastrun

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEP)

.PHONY: clean

clean:
	rm -f $(OBJ) $(DEP) $(TARGET)