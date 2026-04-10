CC      = gcc
CFLAGS  = -Wall -Wextra -O2
LIBS    = -lraylib -lm
TARGET  = compress
SRC     = main.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)
