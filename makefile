CC = gcc
OBJ = data.o ui.o main.o

EXE = run
all: $(EXE)
%.o: %.c
	$(CC) -c $< -o $@

$(EXE): $(OBJ)
	$(CC) -o $@ $(OBJ)

clean:
	rm -f $(EXE).exe $(EXE) *.o *.d core