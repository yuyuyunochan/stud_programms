CC = gcc
CFLAGS = -Wall -Werror
LDFLAGS = -L../mySimpleComputer -lmySimpleComputer
TARGET = pr01

all: $(TARGET)

$(TARGET): pr01.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

pr01.o: pr01.c ../include/mySimpleComputer.h
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): ../mySimpleComputer/libmySimpleComputer.a

../mySimpleComputer/libmySimpleComputer.a:
	$(MAKE) -C ../mySimpleComputer

clean:
	rm -f *.o $(TARGET)
	$(MAKE) -C ../mySimpleComputer clean

run:
	./$(TARGET)