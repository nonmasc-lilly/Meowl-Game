
ifdef DEBUG
CFLAGS  ?= -std=c99 -Wpedantic -Wno-free-labels -g
LDFLAGS ?= -g
else
CFLAGS ?= -std=c99 -Wpedantic -Wno-free-labels -ffunction-sections -fdata-sections -Wl,--gc-sections
LDFLAS ?= -ffunction-sections -fdata-sections -Wl,--gc-sections
endif

all: build/cutscenes.o | build

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

build:
	mkdir -p $@

test/test.o: test/test.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

test/test: test/test.o build/cutscenes.o | build
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $^

ifdef DEBUG
test: test/test FORCE
	fasmg test/test_cutscene.asm test/test_cutscene
	valgrind $< test/test_cutscene
else
test: test/test FORCE
	fasmg test/test_cutscene.asm test/test_cutscene
	$< test/test_cutscene
endif

FORCE:
