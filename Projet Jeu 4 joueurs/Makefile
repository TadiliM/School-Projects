# Déclaration des variables
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I$(INCLUDE_DIR)  
LFLAGS =  # Options de liaison dans le cas où on inclurait des bibliothèques comme <math.h>

# Dossiers
SRC_DIR = ./src
OBJ_DIR = ./obj
BIN_DIR = ./bin
INCLUDE_DIR = ./include

# Liste des fichiers source
SRCS = $(SRC_DIR)/board.c $(SRC_DIR)/card.c $(SRC_DIR)/player.c $(SRC_DIR)/interface.c $(SRC_DIR)/main.c 

OBJS = $(OBJ_DIR)/board.o $(OBJ_DIR)/card.o $(OBJ_DIR)/player.o $(OBJ_DIR)/interface.o $(OBJ_DIR)/main.o


EXEC = $(BIN_DIR)/project

all: $(EXEC)

# Je génére l'exécutable
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(EXEC) $(LFLAGS)

# compilation des fichiers .c en fichiers .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
.PHONY: clean
clean:
	rm -f $(OBJ_DIR)/*.o $(BIN_DIR)/project

.PHONY: check
check:
	$(CC) -fsyntax-only $(SRC_DIR)/player.c  
