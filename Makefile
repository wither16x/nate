CC := gcc
LD := gcc

CFLAGS := -Wall -Wextra -g -O2 -I include $(shell pkg-config --cflags gtk4 vte-2.91-gtk4)
LDFLAGS := $(shell pkg-config --libs gtk4 vte-2.91-gtk4) -lutil

SRC := $(shell find src -name '*.c')
OBJ := $(patsubst src/%.c,build/%.c.o,$(SRC))
TARGET := nate

all: $(TARGET)

$(TARGET): $(OBJ)
	$(LD) $(LDFLAGS) -o $@ $^

build/%.c.o: src/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf build nate

.PHONY: all clean