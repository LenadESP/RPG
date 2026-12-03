# ─────────────────────────────────────────────────────────────
#  RPG — build system
#  make                 -> native linux debug build  (build/game)
#  make run             -> build + launch it
#  make win             -> 64-bit windows .exe       (build/game.exe)
#                          + build/game.zip ready to hand in (exe, the assets the code
#                            uses, settings.conf, README, LICENSE)
#  make RELEASE=1 win   -> optimised, no console window
#  make clean           -> nuke build/
#
#  if raylib is not in /usr/local (e.g. on the school laptop, installed
#  into $HOME/.local without root), pass PREFIX:
#      make PREFIX=$HOME/.local
# ─────────────────────────────────────────────────────────────

NAME    := game
SRC_DIR := src
INC_DIR := include
BIN_DIR := build

# unpack the raylib "win64_mingw-w64" release here, so you end up with
#   lib/raylib-win/include/raylib.h
#   lib/raylib-win/lib/libraylib.a
RAYLIB_WIN := lib/raylib-win

# where raylib lives on this machine. ?= means "use this unless
# something else (the command line, the environment) already set it"
PREFIX ?= /usr/local

# every .c in src/ and its subfolders. the objects keep the same folders
# inside build/ (src/ui/text.c -> build/linux/ui/text.o)
SRCS    := $(shell find $(SRC_DIR) -name '*.c')
OBJ_LIN := $(patsubst $(SRC_DIR)/%.c,$(BIN_DIR)/linux/%.o,$(SRCS))
OBJ_WIN := $(patsubst $(SRC_DIR)/%.c,$(BIN_DIR)/win/%.o,$(SRCS))

# include/ and every folder inside it, so #include "text.h" works
# without writing the folder
INC_DIRS := $(shell find $(INC_DIR) -type d)

# -MMD -MP makes gcc emit .d files listing which headers each .o used,
# so editing a header actually triggers a rebuild. see the -include below.
CFLAGS := -std=c99 -Wall -Wextra -Wno-unused-parameter $(addprefix -I,$(INC_DIRS)) -MMD -MP

ifdef RELEASE
	CFLAGS      += -O2 -DNDEBUG
	LDFLAGS_WIN += -mwindows -s
else
	CFLAGS      += -g -O0
endif

# raylib is built from source as a static lib.
# -L$(PREFIX)/lib: gcc does not always look there by default.
# -lX11 and friends: needed when linking against static raylib.
CC_LIN  := gcc
CF_LIN  := -I$(PREFIX)/include
LIB_LIN := -L$(PREFIX)/lib -lraylib -lm -ldl -lpthread \
           -lX11 -lXrandr -lXinerama -lXcursor -lXi

# make ASAN=1 -> build with AddressSanitizer (leaks, overflows, use-after-free)
ifdef ASAN
	CFLAGS  += -fsanitize=address -fno-omit-frame-pointer
	LIB_LIN += -fsanitize=address
endif

CC_WIN  := x86_64-w64-mingw32-gcc
CF_WIN  := -I$(RAYLIB_WIN)/include
LIB_WIN := -L$(RAYLIB_WIN)/lib -lraylib -lopengl32 -lgdi32 -lwinmm -lpsapi \
           -static -static-libgcc

# ─── rules ───────────────────────────────────────────────────

.PHONY: all win run clean

all: $(BIN_DIR)/$(NAME)

$(BIN_DIR)/$(NAME): $(OBJ_LIN)
	$(CC_LIN) $^ -o $@ $(LIB_LIN)

$(BIN_DIR)/linux/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC_LIN) $(CFLAGS) $(CF_LIN) -c $< -o $@

win: $(BIN_DIR)/$(NAME).zip

$(BIN_DIR)/$(NAME).exe: $(OBJ_WIN)
	$(CC_WIN) $^ -o $@ $(LIB_WIN) $(LDFLAGS_WIN)

# every "assets/..." path written in the code: those are the files the game reads.
# a path built at runtime (TextFormat...) wouldn't show up here: add it to EXTRA_ASSETS
EXTRA_ASSETS :=
USED_ASSETS  := $(shell grep -rhoE '"assets/[^"]+"' $(SRC_DIR) | tr -d '"' | sort -u) $(EXTRA_ASSETS)

# the assets are prerequisites, so if one is missing make stops and says which.
# the exe goes in without its build/ folder (-j), the assets keep their folders.
# settings.conf is the one in the repo, with the default settings
$(BIN_DIR)/$(NAME).zip: $(BIN_DIR)/$(NAME).exe settings.conf README.md LICENSE $(USED_ASSETS)
	rm -f $@
	zip -q -j $@ $(BIN_DIR)/$(NAME).exe
	zip -q $@ settings.conf README.md LICENSE $(USED_ASSETS)

$(BIN_DIR)/win/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC_WIN) $(CFLAGS) $(CF_WIN) -c $< -o $@

run: all
	./$(BIN_DIR)/$(NAME)

clean:
	rm -rf $(BIN_DIR)

# pull in the auto-generated header dependency files, if they exist.
# the leading - means "don't cry if they don't"
-include $(OBJ_LIN:.o=.d) $(OBJ_WIN:.o=.d)