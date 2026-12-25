CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
SRC=src/store.c src/algorithms.c src/persistence.c src/report.c
all: build/hostelops
build/hostelops: src/main.c $(SRC) include/hostelops.h
	mkdir -p build
	$(CC) $(CFLAGS) src/main.c $(SRC) -o $@
build/test_hostelops: tests/test_hostelops.c $(SRC) include/hostelops.h
	mkdir -p build
	$(CC) $(CFLAGS) tests/test_hostelops.c $(SRC) -o $@
test: build/test_hostelops
	./build/test_hostelops
demo: build/hostelops
	./build/hostelops --demo
clean:
	rm -rf build
.PHONY: all test demo clean
