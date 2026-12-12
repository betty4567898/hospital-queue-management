CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g # Ajout de -lm pour math.h dans queue_logic.c
LDFLAGS=

SRCS=main.c patient.c priority_queue.c queue_logic.c cli_interface.c
OBJS=$(SRCS:.c=.o)
EXEC=hospital_queue_manager

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(EXEC) $(LDFLAGS) -lm

%.o: %.c %.h
	$(CC) $(CFLAGS) -c $< -o $@

# Dépendances spécifiques (simplifiées, make peut souvent les inférer)
main.o: main.c patient.h priority_queue.h queue_logic.h cli_interface.h
patient.o: patient.c patient.h
priority_queue.o: priority_queue.c priority_queue.h patient.h
queue_logic.o: queue_logic.c queue_logic.h patient.h priority_queue.h
cli_interface.o: cli_interface.c cli_interface.h patient.h priority_queue.h

clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: all clean

