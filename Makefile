CC := cc
INCLUDES := -Iincludes
CFLAGS := -pedantic -std=c99 -D_POSIX_C_SOURCE=200809L -Werror -Wextra -Wall -MD $(INCLUDES)
AS := nasm
AS_FLAGS := -f elf64 -g -F dwarf
DEBUG_CFLAGS := $(CFLAGS) -g3
NAME := ft_lex
LIBL_NAME := libl.a
BUILD_DIR := .build
DEBUG_DIR := .debug

VPATH := src
SRCS := main.c \
		error.c \
		gen.c \
		nfa/nfa.c \
		nfa/nfa_merge.c \
		dfa/dfa.c \
		utils/vec.c \
		utils/strbuf.c \
		utils/bitset.c \
		utils/tree.c \
		utils/ft_atoi_base.s \
		parser/lex_file.c \
		parser/pattern.c \
		parser/pattern_atom.c \
		parser/pattern_class.c \
		parser/pattern_repeat.c \
		parser/pattern_escape.c \
		parser/charset.c \
		parser/pcur.c \
		parser/parser.c \
		parser/cursor.c \
		hash_map/hash_table.c \
		hash_map/hash_table_utils.c \
		skel/lex.skel

OBJS = $(addprefix $(BUILD_DIR)/, $(addsuffix .o, $(basename $(SRCS))))
DEPS = $(OBJS:.o=.d)
DEBUG_OBJS := $(addprefix $(DEBUG_DIR)/, $(addsuffix .o, $(basename $(SRCS))))

LIBL_SRCS := libl/main.c \
			 libl/yywrap.c
LIBL_OBJS = $(addprefix $(BUILD_DIR)/, $(LIBL_SRCS:.c=.o))
LIBL_DEPS = $(LIBL_OBJS:.o=.d)

all: $(NAME) $(LIBL_NAME)

$(NAME): $(OBJS)
	$(CC) -o $(NAME) $(OBJS)

$(LIBL_NAME): $(LIBL_OBJS)
	ar rcs $(LIBL_NAME) $(LIBL_OBJS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -o $@ -c $<

$(BUILD_DIR)/%.o: %.s | $(BUILD_DIR)
	@mkdir -p $(@D)
	$(AS) $(AS_FLAGS) -MD $(@:.o=.d) -o $@ $<

$(BUILD_DIR)/%.o: %.skel | $(BUILD_DIR)
	@mkdir -p $(@D)
	cd $(<D) && xxd -i $(<F) > $(abspath $(@:.o=.c))
	$(CC) $(CFLAGS) -c $(@:.o=.c) -o $@

debug: $(NAME)_debug

$(NAME)_debug: $(DEBUG_OBJS)
	$(CC) -o $(NAME)_debug $(DEBUG_OBJS)

$(DEBUG_DIR):
	mkdir -p $(DEBUG_DIR)

$(DEBUG_DIR)/%.o: %.c | $(DEBUG_DIR)
	@mkdir -p $(@D)
	$(CC) $(DEBUG_CFLAGS) -o $@ -c $<

$(DEBUG_DIR)/%.o: %.s | $(DEBUG_DIR)
	@mkdir -p $(@D)
	$(AS) $(AS_FLAGS) -MD $(@:.o=.d) -o $@ $<

$(DEBUG_DIR)/%.o: %.skel | $(DEBUG_DIR)
	@mkdir -p $(@D)
	cd $(<D) && xxd -i $(<F) > $(abspath $(@:.o=.c))
	$(CC) $(DEBUG_CFLAGS) -c $(@:.o=.c) -o $@

compile_flags.txt:
	echo $(CFLAGS) | tr ' ' '\n' > compile_flags.txt

test: all
	$(MAKE) -C tester $(T)

clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(DEBUG_DIR)

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME)_debug
	rm -f $(LIBL_NAME)

re: fclean all

# Recompile ft_lex et libl.a si besoin, puis lance les tests de la phase 2
phase2: $(NAME) $(LIBL_NAME)
	$(MAKE) -C tester p2

.PHONY: all clean fclean re debug phase2 test

-include $(DEPS) $(LIBL_DEPS)
