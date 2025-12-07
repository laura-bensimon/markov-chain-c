#include <string.h> // For strlen(), strcmp(), strcpy()
#include "markov_chain.h"

#define MAX(X, Y) (((X) < (Y)) ? (Y) : (X))

#define ONE 1
#define ZERO 0
#define  TEN 10
#define EMPTY -1
#define BOARD_SIZE 100
#define MAX_GENERATION_LENGTH 60
#define TEN 10
#define DICE_MAX 6
#define NUM_OF_TRANSITIONS 20
#define MAX_LINE_LENGTH 1000
#define ARG3 3




static int handle_error(char *error_msg, MarkovChain **database)
{
    printf("%s", error_msg);
    if (database != NULL)
    {
        free_markov_chain(database);
    }
    return EXIT_FAILURE;
}

static bool last_char(void *data_ptr) {
    char *character = (char *)data_ptr;
    if (character == NULL) {
        return false; // Not the last state
    }
    // Check if the character is a period (last state)
    return (*character == '.');
}

static void print_my_char(void *data_ptr) {
    char *random_chars = (char *)data_ptr;
    if (random_chars != NULL) {
        if(last_char(data_ptr)){
            printf("%s", random_chars);
        }else{
            printf("%s ", random_chars);
        }
    }
}

static int compare_char(void *data1_ptr, void *data2_ptr) {
    char *string1 = (char *)data1_ptr;
    char *string2 = (char *)data2_ptr;

    return strcmp(string1, string2);
}

static void free_char(void *data) {
    if(data){
        char *ptr=(char*) data;
        free(ptr);
    }
}

static void *copy_char(void *data_ptr) {
    char *original_data = (char *)data_ptr;
    if (original_data == NULL) {
        return NULL;
    }
    // Calculate the length of the original data string
    int length = strlen(original_data);
    // Allocate memory for the copied data string
    char *copied_data = (char *)malloc((length + 1) * sizeof(char));
    if (copied_data == NULL) {
        return NULL; // Memory allocation failed
    }
    strcpy(copied_data, original_data);
    return copied_data;
}

char *duplicate_string(const char *str) {
    if (str == NULL) {
        return NULL;
    }
    size_t length = strlen(str);
    char *duplicate = malloc(length + 1);
    if (duplicate == NULL) {
        return NULL; // Memory allocation failed
    }
    strcpy(duplicate, str);
    return duplicate;
}


static int fill_database(FILE *fp, int words_to_read,
                         MarkovChain *markov_chain){
    if (fp == NULL || markov_chain == NULL) {
        fprintf(stdout,
                "ERROR: Invalid file pointer or Markov chain.\n");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int max_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        if (strlen(line) == MAX_LINE_LENGTH - 1 &&
        line[MAX_LINE_LENGTH - 2] != '\n') {
            fprintf(stdout, "ERROR: Line length exceeds maximum.\n");
            return EXIT_FAILURE;
        }

        char *word = strtok(line, " \r\n");
        Node *prev = NULL;

        while (word != NULL && (words_to_read == -1 ||
        max_words < words_to_read)) {
            Node *curr_node = add_to_database(markov_chain, word);
            if (!curr_node) {
                fprintf(stdout, "ERROR: Memory allocation failed.\n");
                return EXIT_FAILURE;
            }

            if (prev != NULL) {
                if (!add_node_to_counter_list(prev->data,
                                              curr_node->data, markov_chain)) {
                    fprintf(stdout, "ERROR: Memory allocation failed.\n");
                    return EXIT_FAILURE;
                }
            }

            prev = curr_node;
            word = strtok(NULL, " \r\n");
            max_words++;
        }
    }

    if (words_to_read != -1 && max_words < words_to_read) {
        fprintf(stdout, "WARNING: Read fewer words than requested.\n");
    }

    return EXIT_SUCCESS;
}


static MarkovChain *upload_markovchain(){
    MarkovChain *markov_chain=malloc(sizeof(MarkovChain));
    if ((markov_chain) == NULL) {
        handle_error(ALLOCATION_ERROR_MASSAGE, &markov_chain);
        return NULL;
    }
    LinkedList *linked_list=malloc(sizeof(LinkedList));
    if ((linked_list) == NULL) {
        handle_error(ALLOCATION_ERROR_MASSAGE, &markov_chain);
        free_markov_chain(&markov_chain);
        return NULL;
    }

    markov_chain->database = linked_list;
    markov_chain->print_func= &print_my_char;
    markov_chain->comp_func= &compare_char;
    markov_chain->free_data= &free_char;
    markov_chain->copy_func= &copy_char;
    markov_chain->is_last= &last_char;
    return markov_chain;
}

/**
 * @param argc num of arguments
 * @param argv 1) Seed
 *             2) Number of sentences to generate
 * @return EXIT_SUCCESS or EXIT_FAILURE
// */
int main(int argc, char *argv[]) {
    if (argc < 3 && argc > 4) {
        fprintf(stdout, "USAGE: input not valid\n");
        return EXIT_FAILURE;
    }

    // Parse command line arguments
    unsigned int seed = strtoul(argv[1], NULL, TEN);
    int num_tweets = strtol(argv[2], NULL, TEN);
    int num_words = (argc == 4) ? strtol(argv[4], NULL,
                                         TEN) : EMPTY;

    // Seed the random number generator
    srand(seed);

    // Upload the Markov chain from the text corpus file
    MarkovChain *markov_chain =
            upload_markovchain();
    if (markov_chain == NULL) {
        return EXIT_FAILURE;
    }
    FILE *file = fopen(argv[ARG3], "r");
    if(file==NULL){
        fprintf (stdout, "ERROR: could not open the  file");
        return EXIT_FAILURE;
    }
    fill_database(file,num_words,markov_chain);
    fclose(file);
    // Generate tweets using the Markov chain
    for (int i = 0; i < num_tweets; ++i) {
        printf("Tweet %d: ", i + 1);
        MarkovNode *node_one = get_first_random_node(markov_chain);
        generate_random_sequence(markov_chain, node_one,
                                 MAX_GENERATION_LENGTH);
        printf("\n");
    }
    return EXIT_SUCCESS;
}