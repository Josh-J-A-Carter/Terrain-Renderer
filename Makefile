WEBGL ?= 0

CC = g++

OBJS = src/utilities.cpp src/shader.cpp src/transform.cpp src/object.cpp src/player_movement.cpp src/fbo.cpp src/noise_generator.cpp src/terrain.cpp src/post_processor.cpp src/mesh.cpp src/renderer.cpp src/camera.cpp src/app.cpp src/main.cpp glad/src/glad.c
INCLUDE_PATHS = -I ./include/ -I ./glad/include/ -I ./glm/
LINKER_FLAGS = -lmingw32 -lSDL2main -lSDL2
OBJ_NAME = bin/app

ifeq ($(WEBGL), 1)
	CC = emcc
	LINKER_FLAGS = --preload-file shaders -sUSE_SDL=2 -sFULL_ES3=1 -sWASM=1 -sINITIAL_MEMORY=106168320 -sEXPORTED_FUNCTIONS=_main,_focusin,_focusout -sEXPORT_ES6 -sEXPORTED_RUNTIME_METHODS=ccall,cwrap -sMODULARIZE=1 -sEXPORT_NAME=createTerrainRenderer -sDISABLE_DEPRECATED_FIND_EVENT_TARGET_BEHAVIOR=0
	OBJ_NAME = bin/terrainRenderer.js
endif

all : $(OBJS)
	$(CC) $(OBJS) $(INCLUDE_PATHS) $(COMPILER_FLAGS) $(LINKER_FLAGS) -o $(OBJ_NAME)