V=1
SOURCE_DIR=.
CFLAGS += -Isrc -I../../framework/src -I../../framework/include
BUILD_DIR=build

include $(N64_INST)/include/n64.mk
include ../../tiny3d/t3d.mk
include ../../framework/framework.mk

EXAMPLE_C_FILES := $(wildcard src/*.c src/states/*.c)
FRAMEWORK_C_FILES := $(wildcard ../../framework/src/ecs/*.c ../../framework/src/state/*.c ../../framework/src/systems/*.c ../../framework/runtime/*.c)
OBJS := $(EXAMPLE_C_FILES:%.c=$(BUILD_DIR)/%.o) $(FRAMEWORK_C_FILES:%.c=$(BUILD_DIR)/%.o)
BUILD_DIRS := $(sort $(dir $(OBJS)))

all: prism-shrine.z64
.PHONY: all

filesystem/models/colourful_cube.t3dm: assets/colourful_cube.glb
	@mkdir -p $(dir $@)
	gltf_to_t3d $< $@

$(BUILD_DIR)/filesystem.dfs: filesystem/models/colourful_cube.t3dm | $(BUILD_DIR)
	mkdfs $@ filesystem/

prism-shrine.z64: N64_ROM_TITLE="Prism Shrine"
prism-shrine.z64: $(BUILD_DIR)/prism-shrine.elf $(BUILD_DIR)/filesystem.dfs

$(BUILD_DIR)/prism-shrine.elf: $(OBJS)
$(OBJS): | $(BUILD_DIRS)
$(BUILD_DIRS):
	mkdir -p $@
$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) prism-shrine.z64 filesystem
.PHONY: clean
-include $(OBJS:.o=.d)
