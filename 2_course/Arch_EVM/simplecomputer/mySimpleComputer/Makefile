CC = gcc
CFLAGS = -Wall -Werror
LIBRARY_NAME = libmySimpleComputer.a
OBJ = sc_memory.o sc_commandDEV.o sc_print.o sc_registers.o

all: $(LIBRARY_NAME)

$(LIBRARY_NAME): $(OBJ)
	ar rcs $@ $^

sc_memory.o: sc_memory.c ../include/mySimpleComputer.h
	$(CC) $(CFLAGS) -c $< -o $@

sc_commandDEV.o: sc_commandDEV.c ../include/mySimpleComputer.h
	$(CC) $(CFLAGS) -c $< -o $@

sc_print.o: sc_print.c ../include/mySimpleComputer.h
	$(CC) $(CFLAGS) -c $< -o $@

sc_registers.o: sc_registers.c ../include/mySimpleComputer.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(LIBRARY_NAME)