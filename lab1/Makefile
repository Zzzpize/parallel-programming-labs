CC = gcc
CFLAGS = -O2 -Wall -Wextra -Icommon
LDLIBS = -pthread -lm
BIN = bin

all: $(BIN)/mandelbrot $(BIN)/nbody $(BIN)/nbody_no_output $(BIN)/pth_ll_rwl $(BIN)/test_rwlock

$(BIN)/mandelbrot: mandelbrot/mandelbrot.c common/my_rand.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(BIN)/nbody: nbody/nbody.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(BIN)/nbody_no_output: nbody/nbody.c | $(BIN)
	$(CC) $(CFLAGS) -DNO_OUTPUT -o $@ $^ $(LDLIBS)

$(BIN)/pth_ll_rwl: rwlock/pth_ll_rwl.c common/my_rand.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(BIN)/test_rwlock: rwlock/test_rwlock.c rwlock/my_rwlock.c common/my_rand.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(BIN):
	mkdir -p $(BIN)

clean:
	rm -rf $(BIN)

.PHONY: all clean
