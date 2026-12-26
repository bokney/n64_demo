V=1
SOURCE_DIR=.
CFLAGS += -Isrc -I../../framework/src -I../../framework/include
BUILD_DIR=build

include $(N64_INST)/include/n64.mk
include ../../tiny3d/t3d.mk
include ../../framework/framework.mk

EXAMPLE_C_FILES := $(wildcard src/*.c)
FRAMEWORK_C_FILES := $(wildcard ../../framework/src/ecs/*.c ../../framework/src/state/*.c ../../framework/src/systems/*.c ../../framework/runtime/*.c)
C_FILES := $(EXAMPLE_C_FILES) $(FRAMEWORK_C_FILES)
EXAMPLE_OBJS := $(EXAMPLE_C_FILES:%.c=$(BUILD_DIR)/%.o)
FRAMEWORK_OBJS := $(FRAMEWORK_C_FILES:%.c=$(BUILD_DIR)/%.o)
OBJS := $(EXAMPLE_OBJS) $(FRAMEWORK_OBJS)
BUILD_DIRS := $(sort $(dir $(OBJS)))

all: framework-diagnostics.z64
.PHONY: all

$(BUILD_DIR)/filesystem.dfs: | $(BUILD_DIR)
	@mkdir -p filesystem
	mkdfs $@ filesystem/

framework-diagnostics.z64: N64_ROM_TITLE="Framework Diagnostics"
framework-diagnostics.z64: $(BUILD_DIR)/framework-diagnostics.elf $(BUILD_DIR)/filesystem.dfs

$(BUILD_DIR)/framework-diagnostics.elf: $(OBJS)

$(OBJS): | $(BUILD_DIRS)

$(BUILD_DIRS):
	mkdir -p $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) framework-diagnostics.z64 filesystem
.PHONY: clean

-include $(OBJS:.o=.d)
