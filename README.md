# Markov Chain Text Generator in C

This project implements a modular Markov chain engine in the C programming language.  
It includes a generic linked list library, a Markov chain generator, text parsing utilities,  
and two demonstration programs that use the library.

The project demonstrates:
- Dynamic memory management in C  
- Generic data structures  
- Modular architecture  
- Function pointers  
- Separation between interface (header files) and implementation  
- A working Markov chain generator for text

-------------------------------------------------------------------------------

## Project Structure

linked_list.c  
linked_list.h  
    Implementation of a generic linked list that stores void* data.  
    Used as the internal structure for the Markov chain.

markov_chain.c  
markov_chain.h  
    Implementation of the Markov chain: nodes, transitions, random selection,  
    and dictionary creation.

tweets_generator.c  
    Main program that reads a text file (justdoit_tweets.txt) and generates  
    random sentences based on the Markov chain.

snakes_and_ladders.c  
    Second demonstration program. Uses the same Markov chain library to  
    generate sequences for the Snakes and Ladders board.

makefile  
    Compiles all programs. Produces at least the following executables:  
    - tweets_generator  
    - snakes_and_ladders  

justdoit_tweets.txt  
    Example input file used by tweets_generator.

-------------------------------------------------------------------------------

## How to Compile

Run the command:

    make

This will generate the executables defined in the makefile.

To clean all compiled files:

    make clean

-------------------------------------------------------------------------------

## How to Run

To generate text using the tweets generator:

    ./tweets_generator justdoit_tweets.txt

To run the Snakes and Ladders demonstration:

    ./snakes_and_ladders

-------------------------------------------------------------------------------

## Notes

- The project uses only standard C (C90/C99).  
- No external libraries are required.  
- Memory allocation and freeing are handled explicitly.  
- The design follows the modular structure required by the assignment.

-------------------------------------------------------------------------------

## Author

Laura Bensimon  
Computer Science and Data Science student  
Hebrew University of Jerusalem
