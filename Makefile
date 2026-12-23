CC       = gcc
CFLAGS   = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS  = -lm

SRC_DIR  = source
OBJ_DIR  = obj

SOURCES  = $(SRC_DIR)/main.c $(SRC_DIR)/control.c $(SRC_DIR)/io.c $(SRC_DIR)/process.c $(SRC_DIR)/stats.c
OBJECTS  = $(OBJ_DIR)/main.o $(OBJ_DIR)/control.o $(OBJ_DIR)/io.o $(OBJ_DIR)/process.o $(OBJ_DIR)/stats.o
TARGET   = digital_twin

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

run: $(TARGET)
	./$(TARGET)
