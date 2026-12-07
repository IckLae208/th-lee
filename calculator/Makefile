CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g
TARGET = calculator
OBJS = main.o add.o subtract.o multiply.o divide.o
DEPS = $(OBJS:.o=.d)

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

%.o: %.c Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

clean:
	rm -f $(TARGET) $(TARGET).exe $(OBJS) $(DEPS)
