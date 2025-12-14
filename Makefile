CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lm
OBJ = FFT.o handle_input.o poly_math.o

.PHONY: all clean

all: FFT

FFT: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f FFT $(OBJ)