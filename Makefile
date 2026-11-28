# ============================================================================
# ERL-HUB Makefile
# ============================================================================

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I include
LDFLAGS =

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

SRCS = $(SRC_DIR)/main.cpp \
       $(SRC_DIR)/namespaces.cpp \
       $(SRC_DIR)/relief_cargo.cpp \
       $(SRC_DIR)/relief_vehicles.cpp \
       $(SRC_DIR)/exceptions_streams.cpp

OBJS = $(OBJ_DIR)/main.o \
       $(OBJ_DIR)/namespaces.o \
       $(OBJ_DIR)/relief_cargo.o \
       $(OBJ_DIR)/relief_vehicles.o \
       $(OBJ_DIR)/exceptions_streams.o

TARGET = erl_hub

all: $(OBJ_DIR) $(TARGET)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET) transit_log.bin

run: all
	./$(TARGET)

.PHONY: all clean run
