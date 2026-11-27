CC := gcc
CFLAGS := -Wall -pedantic -std=c23 -g -fsanitize=address
OBJS := collectionADT.o test.o


ej2: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o ej2

collectionADT.o: collectionADT.h collectionADT.c
	$(CC) $(CFLAGS) -c collectionADT.c

test.o: collectionADT.h test.c
	$(CC) $(CFLAGS) -c test.c

clean:
	rm *.o
