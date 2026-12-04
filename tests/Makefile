# ─────────────────────────────────────────────────────────────
#  RPG — tester
#  make                 -> build + run the tests      (build/test/)
#  make clean           -> nuke build/test/
#
#  the game is built from ../src with two changes, both only at build time:
#    - main.c is compiled with main renamed to game_main, so the tester owns main()
#    - some raylib calls are sent to our functions (--wrap), see wrap.c
#  nothing under ../src is touched.
#
#  if raylib is not in /usr/local, pass PREFIX (same as the game's Makefile):
#      make PREFIX=$HOME/.local
# ─────────────────────────────────────────────────────────────

PREFIX ?= /usr/local

ROOT    := ..
SRC_DIR := $(ROOT)/src
INC_DIR := $(ROOT)/include
BIN_DIR := $(ROOT)/build/test
RUN_DIR := $(BIN_DIR)/run
NAME    := game_test

# every .c of the game except main.c, which gets its own rule below
GAME_SRCS := $(shell find $(SRC_DIR) -name '*.c' ! -name main.c)
GAME_OBJS := $(patsubst $(SRC_DIR)/%.c,$(BIN_DIR)/obj/%.o,$(GAME_SRCS)) $(BIN_DIR)/obj/main.o
TEST_OBJS := $(BIN_DIR)/obj/wrap.o $(BIN_DIR)/obj/main_test.o

# include/ and every folder inside it, same as the game
INC_DIRS := $(shell find $(INC_DIR) -type d)

CC      := gcc
CFLAGS  := -std=c99 -Wall -Wextra -Wno-unused-parameter -g -O0 -MMD -MP \
           $(addprefix -I,$(INC_DIRS)) -I$(PREFIX)/include

LIBS := -L$(PREFIX)/lib -lraylib -lm -ldl -lpthread \
        -lX11 -lXrandr -lXinerama -lXcursor -lXi

# each raylib function listed here goes to __wrap_<name> when the game calls it.
# __real_<name> is still the original, for the calls that must reach raylib
WRAPS := -Wl,--wrap=GetTime,--wrap=GetFrameTime,--wrap=WindowShouldClose,--wrap=EndDrawing \
         -Wl,--wrap=IsKeyPressed,--wrap=IsKeyDown,--wrap=IsMouseButtonPressed,--wrap=IsMouseButtonDown \
         -Wl,--wrap=GetMousePosition,--wrap=GetKeyPressed,--wrap=LoadSound,--wrap=PlaySound,--wrap=DrawTextEx

# ─── rules ───────────────────────────────────────────────────

.PHONY: test clean

test: $(BIN_DIR)/$(NAME)
	rm -rf $(RUN_DIR)
	mkdir -p $(RUN_DIR)
	ln -s $(abspath $(ROOT)/assets) $(RUN_DIR)/assets
	cd $(RUN_DIR) && $(abspath $(BIN_DIR)/$(NAME))

$(BIN_DIR)/$(NAME): $(GAME_OBJS) $(TEST_OBJS)
	$(CC) $^ -o $@ $(WRAPS) $(LIBS)

$(BIN_DIR)/obj/main.o: $(SRC_DIR)/main.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -Dmain=game_main -c $< -o $@

$(BIN_DIR)/obj/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/obj/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BIN_DIR)

# auto-generated header dependencies, same trick as the game's Makefile
-include $(GAME_OBJS:.o=.d) $(TEST_OBJS:.o=.d)
