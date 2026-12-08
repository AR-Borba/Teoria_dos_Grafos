CXX       := g++
CXXFLAGS  := -std=c++17 -O2 -Wall -Wextra
DEPFLAGS  := -MMD -MP

SRC_DIR   := Trabalho_de_Implementacao/src
INC_DIR   := Trabalho_de_Implementacao/headers
BUILD_DIR := build
TARGET    := mlst

SRCS      := $(wildcard $(SRC_DIR)/*.cpp)
OBJS      := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS      := $(OBJS:.o=.d)

.PHONY: all debug clean rebuild

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -I$(INC_DIR) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

debug: CXXFLAGS := -std=c++17 -g -O0 -Wall -Wextra -fsanitize=address,undefined
debug: rebuild

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

rebuild: clean all

-include $(DEPS)
