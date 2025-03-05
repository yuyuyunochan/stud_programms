CC = gcc
CFLAGS = -Wall -Werror
LDFLAGS = -LmySimpleComputer -lmySimpleComputer
TARGET = pr01

all: $(TARGET)

$(TARGET): console/pr01.o 
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

console/pr01.o: console/pr01.c include/mySimpleComputer.h
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): mySimpleComputer/libmySimpleComputer.a

mySimpleComputer/libmySimpleComputer.a:
	$(MAKE) -C mySimpleComputer

clean:
	rm -f *.o $(TARGET)
	$(MAKE) -C mySimpleComputer clean

run:
	./$(TARGET)