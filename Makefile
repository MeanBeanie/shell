CFLAGS = -Wall -Wextra -std=c11 -ggdb
TARGET = shell

OBJS = $(patsubst %.c, build/%.o, $(wildcard *.c))

$(TARGET): $(OBJS)
	@gcc -o $@ build/*.o $(CFLAGS)
	@echo $@

build/%.o: %.c $(wildcard *.h)
	@gcc -o $@ -c $< $(CFLAGS)
	@echo $@

.PHONY: clean
clean:
	@rm build/*.o
	@rm $(TARGET)
