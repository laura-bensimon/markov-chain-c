CC = gcc
CFLAGS = -Wall -Wextra -std=c99

all: tweets_generator snakes_and_ladders

tweets_generator: tweets_generator.c markov_chain.c
	$(CC) $(CFLAGS) -o $@ $^

snakes_and_ladders: snakes_and_ladders.c markov_chain.c
	$(CC) $(CFLAGS) -o $@ $^
