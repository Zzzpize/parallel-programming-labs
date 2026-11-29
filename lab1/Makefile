CC = gcc
CFLAGS = -O2 -Wall -Wextra -Icommon
LDLIBS = -pthread
BIN = bin

all: $(BIN)/mandelbrot $(BIN)/pth_ll_rwl

$(BIN)/mandelbrot: mandelbrot/mandelbrot.c common/my_rand.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(BIN)/pth_ll_rwl: rwlock/pth_ll_rwl.c common/my_rand.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(BIN):
	mkdir -p $(BIN)

clean:
	rm -rf $(BIN)

.PHONY: all clean
