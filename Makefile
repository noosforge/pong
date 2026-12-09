CC = clang
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -Iinclude -Iinclude/nn -fsanitize=address
LDFLAGS = -fsanitize=address
LIBTINY_NN = -Llib -ltinynn -lm

SRC = src/ball.c src/terminal.c src/paddle.c src/render.c src/data.c
OBJ = $(SRC:src/%.c=build/%.o)

LIB_OBJ = $(filter-out build/main.o, $(OBJ))

TEST_SRC = tests/main_test.c
TEST_OBJ = $(TEST_SRC:tests/%.c=build/tests/%.o)

pong: main.c $(OBJ)
	$(CC) $(CFLAGS) $^ $(LIBTINY_NN) $(LDFLAGS) -o $@


# clang -Wall -Wextra -Iinclude -c src/ball.c -o build/ball.o
# patter rule: .c -> .o
build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

build/tests/%.o: tests/%.c
	@mkdir -p build/tests
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TEST_OBJ) $(LIB_OBJ)
	$(CC) $^ $(LIBTINY_NN) $(LDFLAGS) -o build/test_runner
	./build/test_runner

train: train.c lib/libtinynn.a
	$(CC) $(CFLAGS) train.c $(LIBTINY_NN) $(LDFLAGS) -o train

.PHONY: clean test
clean:
	rm -rf build pong train
