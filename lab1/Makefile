CC = gcc
CFLAGS = -O2 -Wall -Wextra -Icommon
LDLIBS = -pthread
BIN = bin

all: $(BIN)/pth_ll_rwl

$(BIN)/pth_ll_rwl: rwlock/pth_ll_rwl.c common/my_rand.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

$(BIN):
	mkdir -p $(BIN)

clean:
	rm -rf $(BIN)

.PHONY: all clean
