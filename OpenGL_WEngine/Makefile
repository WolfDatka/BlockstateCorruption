# Compiler settings
CXX = g++
CXXFLAGS = -std=c++20
DEBUG_CXXFLAGS = -Wall -Wextra -O0
FASTDEBUG_CXXFLAGS = -Wall -Wextra -O1
TESRLTEST_CXXFLAGS = -Wall -O2
FULLRELEASE_CXXFLAGS = -O3


# Object directory
OBJ_DIR = ./Obj
BIN_DIR = ./Bin

# Platform and OS info (you may need to adjust these based on your system)
UNAME_S := $(shell uname -s)
UNAME_M := $(shell uname -m)

# All source files
SRC_DIRS = ./Src ./Vendor/Src
SRC_FILES += $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.cpp))
SRC_FILES += $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))

# Include paths
INCLUDE_DIRS = ./Include ./Vendor/Include

# Lib paths
LIB_DIRS = ./Vendor/Lib

## Libs
LNK_LIBS = GL GLU glfw assimp m # GL = OpenGL, GLU = OpenGL Utilities, glfw, assimp = Assimp

Debug:
	@echo "[LOG] Building $@..."
	@mkdir -p $(OBJ_DIR)/$@

	@echo [LOG] Compiling sourcefiles...
	@$(foreach src,$(SRC_FILES),\
		$(CXX) $(CXXFLAGS) $(DEBUG_CXXFLAGS) $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) $(foreach dir,$(LIB_DIRS),-L$(dir)) $(foreach lib,$(LNK_LIBS),-l$(lib)) -c $(src) -o $(OBJ_DIR)/$@/$(basename $(notdir $(src))).o;)

	@echo [LOG] Linking...
	@mkdir -p $(BIN_DIR)/$@-$(UNAME_S)-$(UNAME_M)
	@$(CXX) $(CXXFLAGS) $(DEBUG_CXXFLAGS) $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) $(foreach dir,$(LIB_DIRS),-L$(dir)) $(foreach lib,$(LNK_LIBS),-l$(lib)) $(OBJ_DIR)/$@/*.o -o $(BIN_DIR)/$@-$(UNAME_S)-$(UNAME_M)/OpenGL_WEngine

FastDebug:
	@echo "[LOG] Building $@..."
	@mkdir -p $(OBJ_DIR)/$@

	@echo [LOG] Compiling sourcefiles...
	@$(foreach src,$(SRC_FILES),\
		$(CXX) $(CXXFLAGS) $(FASTDEBUG_CXXFLAGS) $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) $(foreach dir,$(LIB_DIRS),-L$(dir)) $(foreach lib,$(LNK_LIBS),-l$(lib)) -c $(src) -o $(OBJ_DIR)/$@/$(basename $(notdir $(src))).o;)

	@echo [LOG] Linking...
	@mkdir -p $(BIN_DIR)/$@-$(UNAME_S)-$(UNAME_M)
	@$(CXX) $(CXXFLAGS) $(FASTDEBUG_CXXFLAGS) $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) $(foreach dir,$(LIB_DIRS),-L$(dir)) $(foreach lib,$(LNK_LIBS),-l$(lib)) $(OBJ_DIR)/$@/*.o -o $(BIN_DIR)/$@-$(UNAME_S)-$(UNAME_M)/OpenGL_WEngine

TestRelease:
	@echo "[LOG] Building $@..."
	@mkdir -p $(OBJ_DIR)/$@

	@echo [LOG] Compiling sourcefiles...
	@$(foreach src,$(SRC_FILES),\
		$(CXX) $(CXXFLAGS) $(TESRLTEST_CXXFLAGS) $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) $(foreach dir,$(LIB_DIRS),-L$(dir)) $(foreach lib,$(LNK_LIBS),-l$(lib)) -c $(src) -o $(OBJ_DIR)/$@/$(basename $(notdir $(src))).o;)

	@echo [LOG] Linking...
	@mkdir -p $(BIN_DIR)/$@-$(UNAME_S)-$(UNAME_M)
	@$(CXX) $(CXXFLAGS) $(TESRLTEST_CXXFLAGS) $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) $(foreach dir,$(LIB_DIRS),-L$(dir)) $(foreach lib,$(LNK_LIBS),-l$(lib)) $(OBJ_DIR)/$@/*.o -o $(BIN_DIR)/$@-$(UNAME_S)-$(UNAME_M)/OpenGL_WEngine

FullRelease:
	@echo "[LOG] Building $@..."
	@mkdir -p $(OBJ_DIR)/$@

	@echo [LOG] Compiling sourcefiles...
	@$(foreach src,$(SRC_FILES),\
		$(CXX) $(CXXFLAGS) $(FULLRELEASE_CXXFLAGS) $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) $(foreach dir,$(LIB_DIRS),-L$(dir)) $(foreach lib,$(LNK_LIBS),-l$(lib)) -c $(src) -o $(OBJ_DIR)/$@/$(basename $(notdir $(src))).o;)

	@echo [LOG] Linking...
	@mkdir -p $(BIN_DIR)/$@-$(UNAME_S)-$(UNAME_M)
	@$(CXX) $(CXXFLAGS) $(FULLRELEASE_CXXFLAGS) $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) $(foreach dir,$(LIB_DIRS),-L$(dir)) $(foreach lib,$(LNK_LIBS),-l$(lib)) $(OBJ_DIR)/$@/*.o -o $(BIN_DIR)/$@-$(UNAME_S)-$(UNAME_M)/OpenGL_WEngine

clean:
	@rm -rf $(OBJ_DIR) $(BIN_DIR)
