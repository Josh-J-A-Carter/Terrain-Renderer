OBJS = src/main.cpp

CC = g++

INCLUDE_PATHS = -I ./include

LINKER_FLAGS = -lmingw32 -lSDL2main -lSDL2

OBJ_NAME = bin/app

all : $(OBJS)
	$(CC) $(OBJS) $(INCLUDE_PATHS) $(COMPILER_FLAGS) $(LINKER_FLAGS) -o $(OBJ_NAME)