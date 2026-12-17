.PHONY: build
.PHONY: clean

CC = clang
CFLAGS := -std=c99 -Wall -Wextra -g -O0 -Wpedantic -Wshadow -Wvla -Wno-non-literal-null-conversion -fsanitize=address -fno-omit-frame-pointer
CINCLUDE = -Iinclude
OBJS := build/main.o build/input.o build/tokenisator.o build/handle_args.o build/lexer.o build/utils.o build/worder.o

frsh: $(OBJS)
	$(CC) -fsanitize=address -fno-omit-frame-pointer -o $@ $^ 

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) $(CINCLUDE) -c $< -o $@

build/%.o: src/parser/%.c | build
	$(CC) $(CFLAGS) $(CINCLUDE) -c $< -o $@
build:
	mkdir -p build

clean:
	rm -rf build
	rm -f frsh