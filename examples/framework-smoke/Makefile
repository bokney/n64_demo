CC ?= cc
CFLAGS ?= -std=gnu17 -Wall -Wextra

FRAMEWORK := ../../framework/src
MOCKS := ../../tests/mocks
UNITY := ../../unity/src

SOURCES := \
	src/main.c \
	$(FRAMEWORK)/ecs/ecs.c \
	$(FRAMEWORK)/state/state.c \
	$(FRAMEWORK)/systems/transform_components.c \
	$(FRAMEWORK)/systems/input_components.c \
	$(FRAMEWORK)/systems/render_components.c \
	$(FRAMEWORK)/systems/lighting_components.c \
	$(FRAMEWORK)/systems/camera_components.c

BUILD_DIR := build
TARGET := $(BUILD_DIR)/framework-smoke

.PHONY: all run clean

all: $(TARGET)


$(TARGET): $(SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(MOCKS) -I$(FRAMEWORK) -I$(UNITY) $(SOURCES) -o $@

$(BUILD_DIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)
