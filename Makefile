SRC_DIR := src
BUILD_DIR := build

EXE := $(BUILD_DIR)/main
SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

ROOT_DIR := $(dir $(realpath $(lastword $(MAKEFILE_LIST))))

ifeq ($(OS),Windows_NT)
	SHELL := cmd.exe
	RM_DIR = rmdir $(BUILD_DIR) -Recurse -Force
    RM_FILE = del $(EXE).exe
    MKDIR = mkdir $(BUILD_DIR)
    TARGET_EXT := .exe
	LDLIBS := -lws2_32 
else
    RM_DIR = rm -rf $(BUILD_DIR)
    RM_FILE = rm -f $(EXE)
	MKDIR = mkdir -p $(BUILD_DIR)
    TARGET_EXT :=
	LDLIBS := 
endif

CPPFLAGS := -Iinclude -MMD -MP -DROOT_DIR=\"$(ROOT_DIR)\"
CFLAGS   := -Wall
LDFLAGS  := -pthread

.PHONY: all clean

all: $(EXE)

$(EXE): $(OBJ) | $(BUILD_DIR)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo $(ROOT_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	$(MKDIR)

clean:
	$(RM_DIR)
	$(RM_FILE)

-include $(OBJ:.o=.d)
