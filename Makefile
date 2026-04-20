PROJECT := namur_ms51

SDCC ?= sdcc
PACKIHX ?= packihx
CC ?= cc

BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/obj
TEST_BUILD_DIR := $(BUILD_DIR)/test

FW_INCLUDES := -Iinclude -Isrc/app -Isrc/bsp/ms51 -Iexternal/nuvoton/ms51/include
FW_CFLAGS := -mmcs51 --model-small --std-c99 --opt-code-size $(FW_INCLUDES)

FW_SRCS := \
	src/main.c \
	src/app/namur_logic.c \
	src/bsp/ms51/clock.c \
	src/bsp/ms51/gpio.c \
	src/bsp/ms51/adc.c \
	src/bsp/ms51/delay.c \
	src/bsp/ms51/platform_ms51.c

FW_OBJS := $(patsubst src/%.c,$(OBJ_DIR)/%.rel,$(FW_SRCS))

TEST_CFLAGS := -std=c99 -Wall -Wextra -Werror -Iinclude -Isrc/app -Itests/mocks
TEST_SRCS := tests/test_namur_logic.c src/app/namur_logic.c tests/mocks/mock_platform.c
TEST_BIN := $(TEST_BUILD_DIR)/test_namur_logic

.PHONY: all firmware clean test

all: firmware

firmware: $(BUILD_DIR)/$(PROJECT).ihx $(BUILD_DIR)/$(PROJECT).hex

$(OBJ_DIR)/%.rel: src/%.c
	@mkdir -p "$(dir $@)"
	$(SDCC) $(FW_CFLAGS) -c "$<" -o "$@"

$(BUILD_DIR)/$(PROJECT).ihx: $(FW_OBJS)
	@mkdir -p "$(dir $@)"
	$(SDCC) $(FW_CFLAGS) $(FW_OBJS) -o "$@"

$(BUILD_DIR)/$(PROJECT).hex: $(BUILD_DIR)/$(PROJECT).ihx
	$(PACKIHX) "$<" > "$@"

test: $(TEST_BIN)
	"$(TEST_BIN)"

$(TEST_BIN): $(TEST_SRCS)
	@mkdir -p "$(dir $@)"
	$(CC) $(TEST_CFLAGS) $(TEST_SRCS) -o "$@"

clean:
	rm -rf "$(BUILD_DIR)"
