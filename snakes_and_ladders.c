#include <string.h> // For strlen(), strcmp(), strcpy()
#include "markov_chain.h"

#define MAX(X, Y) (((X) < (Y)) ? (Y) : (X))

#define ONE 1
#define ZERO 0
#define EMPTY -1
#define BOARD_SIZE 100
#define MAX_GENERATION_LENGTH 60
#define TEN 10
#define DICE_MAX 6
#define NUM_OF_TRANSITIONS 20

/**
 * represents the transitions by ladders and snakes in the game
 * each tuple (x,y) represents a ladder from x to if x<y or a snake otherwise
 */
const int transitions[][2] = {{13, 4},
                              {85, 17},
                              {95, 67},
                              {97, 58},
                              {66, 89},
                              {87, 31},
                              {57, 83},
                              {91, 25},
                              {28, 50},
                              {35, 11},
                              {8,  30},
                              {41, 62},
                              {81, 43},
                              {69, 32},
                              {20, 39},
                              {33, 70},
                              {79, 99},
                              {23, 76},
                              {15, 47},
                              {61, 14}};

/**
 * struct represents a Cell in the game board
 */
typedef struct Cell {
    int number; // Cell number 1-100
    int ladder_to;  // ladder_to represents
    int snake_to;  // is one from this square
    //both ladder_to and snake_to sho
} Cell;

/** Error handler **/
static int handle_error(char *error_msg, MarkovChain **database)
{
    printf("%s", error_msg);
    if (database != NULL)
    {
        free_markov_chain(database);
    }
    return EXIT_FAILURE;
}

static void cell_print(void *data_ptr) {
    Cell *cell = (Cell *)data_ptr;
    if (cell != NULL) {
        printf("[%d]", cell->number);
        if (cell->ladder_to != EMPTY) {
            printf("-ladder to %d -> ", cell->ladder_to);
        } else if (cell->snake_to != EMPTY) {
            printf("-snake to %d -> ", cell->snake_to);
        } else if (cell->number != BOARD_SIZE) {
            printf(" -> ");
        }
    }
}


static int compare(void *comp_cell1, void *comp_cell2) {
    Cell *first = (Cell*)comp_cell1;
    Cell *second = (Cell*)comp_cell2;

    if (first->number > second->number) {
        return ONE; // Positive value if the first is bigger
    } else if (first->number < second->number) {
        return EMPTY; // Negative value if the second is bigger
    } else {
        return ZERO; // 0 if equal
    }
}

static void cell_free(void *data) {
    if (data != NULL) {
        Cell *cell = (Cell*)data;
        free(cell);
    }
}

static void* cell_copy(void *data) {
    if (data == NULL) {
        return NULL;
    }
    Cell *original_cell = (Cell*)data;
    // Allouer de la mémoire pour une nouvelle cellule
    Cell *copied_cell = (Cell*)malloc(sizeof(Cell));
    if (copied_cell == NULL) {
        return NULL; // Échec de l'allocation de mémoire
    }
    // Copier les valeurs de la cellule originale dans la nouvelle cellule
    copied_cell->number = original_cell->number;
    copied_cell->ladder_to = original_cell->ladder_to;
    copied_cell->snake_to = original_cell->snake_to;
    return copied_cell;
}

static bool last_cell(void *data) {
    Cell *cell = (Cell *)data;
    return (cell->number == BOARD_SIZE);
}


static int create_board(Cell *cells[BOARD_SIZE])
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        cells[i] = malloc(sizeof(Cell));
        if (cells[i] == NULL)
        {
            for (int j = 0; j < i; j++) {
                free(cells[j]);
            }
            handle_error(ALLOCATION_ERROR_MASSAGE,NULL);
            return EXIT_FAILURE;
        }
        *(cells[i]) = (Cell) {i + 1, EMPTY, EMPTY};
    }

    for (int i = 0; i < NUM_OF_TRANSITIONS; i++)
    {
        int from = transitions[i][0];
        int to = transitions[i][1];
        if (from < to)
        {
            cells[from - 1]->ladder_to = to;
        }
        else
        {
            cells[from - 1]->snake_to = to;
        }
    }
    return EXIT_SUCCESS;
}

/**
 * fills database
 * @param markov_chain
 * @return EXIT_SUCCESS or EXIT_FAILURE
 */
static int fill_database(MarkovChain *markov_chain)
{
    Cell* cells[BOARD_SIZE];
    if(create_board(cells) == EXIT_FAILURE)
    {
        return EXIT_FAILURE;
    }
    MarkovNode *from_node = NULL, *to_node = NULL;
    size_t index_to;
    for (size_t i = 0; i < BOARD_SIZE; i++)
    {
        add_to_database(markov_chain, cells[i]);
    }

    for (size_t i = 0; i < BOARD_SIZE; i++)
    {
        from_node = get_node_from_database(markov_chain,cells[i])->data;

        if (cells[i]->snake_to != EMPTY || cells[i]->ladder_to != EMPTY)
        {
            index_to = MAX(cells[i]->snake_to,cells[i]->ladder_to) - 1;
            to_node = get_node_from_database(markov_chain, cells[index_to])
                    ->data;
            add_node_to_counter_list(from_node, to_node, markov_chain);
        }
        else
        {
            for (int j = 1; j <= DICE_MAX; j++)
            {
                index_to = ((Cell*) (from_node->data))->number + j - 1;
                if (index_to >= BOARD_SIZE)
                {
                    break;
                }
                to_node = get_node_from_database(markov_chain, cells[index_to])
                        ->data;
                add_node_to_counter_list(from_node, to_node, markov_chain);
            }
        }
    }
    // free temp arr
    for (size_t i = 0; i < BOARD_SIZE; i++)
    {
        free(cells[i]);
    }
    return EXIT_SUCCESS;
}

int valid_arg(int argc){
    if(argc !=3){
        fprintf(stdout,"USAGE: only 3 args are accepted");
        return 1;
    }
    return 0;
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
        return NULL;
    }

    markov_chain->database = linked_list;
    markov_chain->print_func= &cell_print;
    markov_chain->comp_func= &compare;
    markov_chain->free_data= &cell_free;
    markov_chain->copy_func= &cell_copy;
    markov_chain->is_last= &last_cell;

    if(fill_database (markov_chain) == EXIT_FAILURE) {
        handle_error(ALLOCATION_ERROR_MASSAGE, &markov_chain);
        free_markov_chain(&markov_chain);
        return NULL;
    }

    return markov_chain;
}

/**
 * @param argc num of arguments
 * @param argv 1) Seed
 *             2) Number of sentences to generate
 * @return EXIT_SUCCESS or EXIT_FAILURE
 */
int main(int argc, char *argv[]){
    if (valid_arg(argc)==1){
        return EXIT_FAILURE;
    }
    //creer database
    MarkovChain *markov_chain= upload_markovchain();
    if (!markov_chain){
        return EXIT_FAILURE;
    }

    char *end;
    int seed= strtol(argv[1],&end,TEN);
    srand(seed);

    char *end2;
    int len= strtol(argv[2],&end2,TEN);

    MarkovNode *node_one = markov_chain->database->first->data;
    for(int t=1;t <len+1;t++){
        fprintf(stdout,"Random Walk %d: ",t);
        generate_random_sequence(markov_chain, node_one,MAX_GENERATION_LENGTH);
        //printf(" ");
        printf("\n");
    }
    return EXIT_SUCCESS;
}
