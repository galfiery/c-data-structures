CC := gcc

CFLAGS := -Wall -Wextra -Wpedantic -Werror -std=c17
BUILD_DIR := build

# Moduli del progetto
MODULES := linked-lists stack queue

# Dipendenze tra moduli: <modulo>_DEPS elenca i moduli da linkare insieme
stack_DEPS := linked-lists
queue_DEPS := linked-lists

# File oggetto di un modulo
module_objs = $(patsubst $(1)/src/%.c,$(BUILD_DIR)/$(1)/%.o,$(wildcard $(1)/src/*.c))

# File oggetto di tutti i moduli
OBJS := $(foreach module,$(MODULES),$(call module_objs,$(module)))

# Include path di un modulo e delle sue dipendenze
module_includes = $(foreach m,$(1) $($(1)_DEPS),-I$(m)/include)

# Directory degli esempi e relativi eseguibili
EXAMPLE_DIRS := $(patsubst %/main.c,%,$(wildcard examples/*/main.c))
TARGETS := $(addprefix $(BUILD_DIR)/,$(addsuffix /main.exe,$(EXAMPLE_DIRS)))

.PHONY: all clean

all: $(OBJS) $(TARGETS)

# Genera le regole per ciascun modulo
define MODULE_template

$(BUILD_DIR)/$(1)/%.o: $(1)/src/%.c
	@mkdir -p $$(dir $$@)
	$$(CC) $$(CFLAGS) -I. $(call module_includes,$(1)) -c $$< -o $$@

$(BUILD_DIR)/examples/$(1)/main.o: examples/$(1)/main.c
	@mkdir -p $$(dir $$@)
	$$(CC) $$(CFLAGS) -I. $(call module_includes,$(1)) -c $$< -o $$@

$(BUILD_DIR)/examples/$(1)/main.exe: $(BUILD_DIR)/examples/$(1)/main.o $(foreach m,$(1) $($(1)_DEPS),$(call module_objs,$(m)))
	$$(CC) $$^ -o $$@

endef

$(foreach module,$(MODULES),$(eval $(call MODULE_template,$(module))))

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGETS)
