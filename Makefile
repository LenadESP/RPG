# ─────────────────────────────────────────────────────────────
#  RPG — build system
#  make                 -> native linux debug build  (build/ElUltimoHabitante)
#  make run             -> build + launch it
#  make win             -> 64-bit windows .exe       (build/ElUltimoHabitante.exe)
#                          + build/assets/ (only the assets the code uses) and
#                            build/ElUltimoHabitante.zip ready to hand in (exe, assets, README, LICENSE)
#                          if res/icon.ico exists, the .exe gets it as its icon
#  make RELEASE=1 win   -> optimised, no console window
#  make clean           -> nuke build/
#
#  if raylib is not in /usr/local (e.g. on the school laptop, installed
#  into $HOME/.local without root), pass PREFIX:
#      make PREFIX=$HOME/.local
# ─────────────────────────────────────────────────────────────

NAME    := ElUltimoHabitante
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

# the .exe icon: windres turns res/icon.rc (which points at res/icon.ico) into an
# object that gets linked like any other .o. no icon.ico yet -> no icon, same .exe as before
WINDRES  := x86_64-w64-mingw32-windres
ICON_ICO := res/icon.ico
ICON_OBJ :=
ifneq ($(wildcard $(ICON_ICO)),)
	ICON_OBJ := $(BIN_DIR)/win/icon.o
endif

# ─── rules ───────────────────────────────────────────────────

.PHONY: all win run clean

all: $(BIN_DIR)/$(NAME)

$(BIN_DIR)/$(NAME): $(OBJ_LIN)
	$(CC_LIN) $^ -o $@ $(LIB_LIN)

$(BIN_DIR)/linux/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC_LIN) $(CFLAGS) $(CF_LIN) -c $< -o $@

win: $(BIN_DIR)/$(NAME).zip

$(BIN_DIR)/$(NAME).exe: $(OBJ_WIN) $(ICON_OBJ)
	$(CC_WIN) $^ -o $@ $(LIB_WIN) $(LDFLAGS_WIN)

$(BIN_DIR)/win/icon.o: res/icon.rc $(ICON_ICO)
	@mkdir -p $(dir $@)
	$(WINDRES) -I res $< -O coff -o $@

# every "assets/..." path written in the code: those are the files the game reads.
# a path built at runtime (TextFormat...) wouldn't show up here: add it to EXTRA_ASSETS
# (one per line, it goes through printf)
EXTRA_ASSETS :=

# some asset names have spaces ("26 - Lost Village.ogg") and make splits words on
# spaces, so the list never becomes a make variable: it goes to a file, one per line,
# and a shell loop copies each one into build/assets/. if one is missing cp says
# which and make stops.
# no settings.conf: without it the game starts with the defaults written in the code
$(BIN_DIR)/$(NAME).zip: $(BIN_DIR)/$(NAME).exe README.md LICENSE
	rm -rf $@ $(BIN_DIR)/assets
	grep -rhoE '"assets/[^"]+"' $(SRC_DIR) $(INC_DIR) | tr -d '"' | sort -u > $(BIN_DIR)/assets.txt
	printf '%s\n' $(EXTRA_ASSETS) | grep . >> $(BIN_DIR)/assets.txt || true
	while IFS= read -r asset; do \
		mkdir -p "$(BIN_DIR)/$$(dirname "$$asset")"; \
		cp "$$asset" "$(BIN_DIR)/$$asset" || exit 1; \
	done < $(BIN_DIR)/assets.txt
	cp README.md LICENSE $(BIN_DIR)/
	cd $(BIN_DIR) && zip -q -r $(NAME).zip $(NAME).exe assets README.md LICENSE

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