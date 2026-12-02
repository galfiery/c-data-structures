
CC := gcc

CFLAGS := -Wall -Wextra -Wpedantic -Werror -std=c17
BUILD_DIR := build

# Moduli del progetto
MODULES := linked-lists

# Directory degli esempi e relativi eseguibili
EXAMPLE_DIRS := $(patsubst %/main.c,%,$(wildcard examples/*/main.c))
TARGETS := $(addprefix $(BUILD_DIR)/,$(addsuffix /main.exe,$(EXAMPLE_DIRS)))

.PHONY: all clean

all: $(TARGETS)

# Genera le regole per ciascun modulo
define MODULE_template

$(BUILD_DIR)/$(1)/%.o: $(1)/src/%.c
	@mkdir -p $$(dir $$@)
	$$(CC) $$(CFLAGS) -I$(1)/include -c $$< -o $$@

$(BUILD_DIR)/examples/$(1)/main.o: examples/$(1)/main.c
	@mkdir -p $$(dir $$@)
	$$(CC) $$(CFLAGS) -I$(1)/include -c $$< -o $$@

$(BUILD_DIR)/examples/$(1)/main.exe: $(BUILD_DIR)/examples/$(1)/main.o $$(patsubst $(1)/src/%.c,$(BUILD_DIR)/$(1)/%.o,$$(wildcard $(1)/src/*.c))
	$$(CC) $$^ -o $$@

endef

$(foreach module,$(MODULES),$(eval $(call MODULE_template,$(module))))

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGETS)
