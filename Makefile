OBJS = src/utilities.cpp src/shader.cpp src/transform.cpp src/context.cpp src/object.cpp src/camera.cpp src/main.cpp glad/src/glad.c

CC = g++

INCLUDE_PATHS = -I ./include/ -I ./glad/include/ -I ./glm/

LINKER_FLAGS = -lmingw32 -lSDL2main -lSDL2

OBJ_NAME = bin/app

all : $(OBJS)
	$(CC) $(OBJS) $(INCLUDE_PATHS) $(COMPILER_FLAGS) $(LINKER_FLAGS) -o $(OBJ_NAME)