ifdef DEBUG
CFLAGS ?= -g
endif

all: build/ctc

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

build/ctc: build/main.o build/lex.o | build
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

build:
	mkdir -p $@

ifdef DEBUG
test: build/ctc FORCE
	valgrind $< test/test.ct test/test.asm
else
test: build/ctc FORCE
	$< test/test.ct test/test.ctbin && ../test/test test/test.ctbin
endif

FORCE:
