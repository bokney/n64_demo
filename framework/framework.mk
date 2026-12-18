# Reusable framework build inputs. The consuming project owns the output paths.
FRAMEWORK_ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
FRAMEWORK_SRC_DIR := $(FRAMEWORK_ROOT)/src
FRAMEWORK_INCLUDE_DIR := $(FRAMEWORK_ROOT)/include
CFLAGS += -I$(FRAMEWORK_INCLUDE_DIR)

FRAMEWORK_C_FILES := $(wildcard \
	$(FRAMEWORK_SRC_DIR)/ecs/*.c \
	$(FRAMEWORK_SRC_DIR)/state/*.c \
	$(FRAMEWORK_SRC_DIR)/systems/*.c \
	$(FRAMEWORK_SRC_DIR)/runtime/*.c)
