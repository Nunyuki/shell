CFLAGS = -g -Wall -Wextra -pedantic
CC = gcc

PROGRAMS = dash test_split_input test_all_spaces test_add_path test_find_exec test_find_path

.PHONY: all clean

all: $(PROGRAMS)

dash: dash.o fonction.o 
	$(CC) -o $@ $(CFLAGS) $^ 

test_split_input: Test_Dash/test_split_input.o fonction.o
	$(CC) -o $@ $(CFLAGS) $^

test_all_spaces: Test_Dash/test_all_spaces.o fonction.o
	$(CC) -o $@ $(CFLAGS) $^

test_add_path: Test_Dash/test_add_path.o fonction.o
	$(CC) -o $@ $(CFLAGS) $^

test_find_exec: Test_Dash/test_find_exec.o fonction.o
	$(CC) -o $@ $(CFLAGS) $^

test_find_path: Test_Dash/test_find_path.o fonction.o
	$(CC) -o $@ $(CFLAGS) $^	

fonction.o: fonction.c 
	$(CC) -c $(CFLAGS) fonction.c 

clean:
	rm -f *.o *~ $(PROGRAMS) Test_Dash/*.o
	find Test_Dash -type f ! -name "*.c" ! -name "minunit.h" -executable -delete