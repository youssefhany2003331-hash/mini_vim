CC     = gcc
CFLAGS = -Wall -Wextra -std=c11
OBJS   = main.o buffer.o command.o display.o editor.o insert.o normal.o undo.o

minivim: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

$(OBJS): *.h

clean:
	rm -f minivim $(OBJS)
