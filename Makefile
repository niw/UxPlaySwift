.DEFAULT_GOAL := format

CLANG_FORMAT ?= clang-format

.PHONY: format
format:
	find Sources -name '*.c' -o -name '*.h' | xargs $(CLANG_FORMAT) -i
