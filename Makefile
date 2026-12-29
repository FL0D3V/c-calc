CC := gcc
CFLAGS := -Wall -Wextra -Wpedantic -Wswitch-enum -std=c11 # -Werror -> Treat all warnings as errors
LDLIBS := -lm
LDFLAGS := 
INCLUDE_DIRS := -Ithirdparty
TARGET := ccalc

SRC_DIR := src
OBJ_DIR	:= obj
BIN_DIR	:= bin

TEST_INPUT := " 100.53 + sqrt(3.5 - EN) + cos(44.23 *   6.4 ^ 2) /   8.3 + ln(10) - PI + ln(5 ^ EC)"

EXE := $(BIN_DIR)/$(TARGET)
SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(EXE)

debug: CFLAGS += -ggdb
debug: all

# release: CFLAGS += -O3
# release: all

release: CFLAGS += -O3
# release: CFLAGS += -g
# release: CFLAGS += -fsanitize=address,undefined
# release: CFLAGS += -mincoming-stack-boundary=3
# release: LDFLAGS += -fsanitize=address,undefined
release: all

remake: clean all

remakeDebug: clean debug

remakeRelease: clean release

$(EXE): $(OBJ) | $(BIN_DIR)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(INCLUDE_DIRS) $(CFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	mkdir -p $@

check1: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input -i $(TEST_INPUT) -v

check2: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input $(TEST_INPUT) -v

check3: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input $(TEST_INPUT)

check4: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ test -v

check5: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ system-test -v

check6: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input -f ./examples/basic01/input01.eval

check7: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input -v -f ./examples/basic01/input01.eval

check8: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input -f ./examples/linking01/input.eval -l ./examples/linking01/lib.link

check9: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input -v -f ./examples/linking01/input.eval -l ./examples/linking01/lib.link

check10: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input -f ./examples/basic01/input02.eval

check11: $(EXE)
	valgrind -s --leak-check=full --track-origins=yes --show-leak-kinds=all $^ input -v -f ./examples/basic01/input02.eval

test1: $(EXE)
	$^ test -v
	
test2: $(EXE)
	$^ system-test -v

cli: $(EXE)
	$^ cli

clean:
	@$(RM) -rv $(BIN_DIR) $(OBJ_DIR)

run: $(EXE)
	./$(EXE) input -i $(TEST_INPUT)

runv: $(EXE)
	./$(EXE) input -v -i $(TEST_INPUT)

.PHONY: all check1 check2 check3 check4 check5 check6 check7 check8 check9 check10 check11 test1 test2 cli clean remake remakeDebug remakeRelease debug release run runv

-include $(OBJ:.o=.d)
