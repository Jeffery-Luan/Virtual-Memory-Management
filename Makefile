CC = gcc
CFLAGS = -Wall -Wextra -O3
OBJS = main.o memory.o tlb.o utils.o

translate: $(OBJS)
	$(CC) $(CFLAGS) -o translate $(OBJS)

main.o: main.c memory.h tlb.h utils.h
memory.o: memory.c memory.h tlb.h utils.h
tlb.o: tlb.c tlb.h memory.h
utils.o: utils.c utils.h memory.h

clean:
	rm -f *.o translate
