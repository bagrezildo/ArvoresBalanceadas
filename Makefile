CXX = g++
CXXFLAGS = -Wall -pedantic -O2 -std=c++17 -I./include -pipe
LDFLAGS = 

SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin
RES_DIR = resultados

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
EXEC = $(BIN_DIR)/benchmark_arvores

.PHONY: all clean test express

all: $(EXEC)

$(EXEC): $(OBJS) | $(BIN_DIR)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(RES_DIR):
	mkdir -p $(RES_DIR)

clean:
	rm -rf $(BUILD_DIR)/*.o $(EXEC) $(RES_DIR) $(BIN_DIR) $(BUILD_DIR)

test: all | $(RES_DIR)
	./$(EXEC) 10000 50000 100000 250000 500000

express: all | $(RES_DIR)
	./$(EXEC) --insert 50 30 70 20 40 60 80