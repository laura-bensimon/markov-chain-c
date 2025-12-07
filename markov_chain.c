//
// Created by laura on 04/02/2024.
//
#include <string.h>
#include "markov_chain.h"


int get_random_number(int max_number)
{
    return rand() % max_number;
}

/**
 * Get one random state from the given markov_chain's database.
 * @param markov_chain
 * @return
 */
MarkovNode* get_first_random_node(MarkovChain *markov_chain) {
    if (markov_chain == NULL || markov_chain->database->size == 0
    ) {
        return NULL; // Return NULL if chain or database is empty
    }

    int num_nodes = markov_chain->database->size;
    int random_index;
    do {
        random_index = get_random_number(num_nodes);

        Node *current_node = markov_chain->database->first;

        // Move to the randomly selected node
        for (int i = 0; i < random_index; i++) {
            current_node = current_node->next;
        }

        // Check if the selected node's data ends with punctuation
        MarkovNode *selected_markov_node =
                (MarkovNode *) current_node->data;
        if (!(markov_chain->is_last(selected_markov_node))) {
            return selected_markov_node;
        }
    } while (1); // Loop indefinitely until a suitable node is found
}

/**
 * Choose randomly the next state, depend on it's occurrence frequency.
 * @param state_struct_ptr MarkovNode to choose from
 * @return MarkovNode of the chosen state
 */
MarkovNode* get_next_random_node(MarkovNode *state_struct_ptr) {
    if (state_struct_ptr == NULL ||
    state_struct_ptr->frequencies_list == NULL) {
        return NULL;
    }
    int total_frequency = 0;
    int l =0;
    while (state_struct_ptr->frequencies_list[l].markov_node != NULL) {
        total_frequency +=
                state_struct_ptr->frequencies_list[l].frequency;
        l++;
    }

    // Generate a random number within the range of total frequency
    int random_index = get_random_number(total_frequency);

    int cumulative_frequency = 0;
    for (int i = 0; i < l; i++) {
        cumulative_frequency +=
                state_struct_ptr->frequencies_list[i].frequency;
        if (random_index < cumulative_frequency) {
            return state_struct_ptr->frequencies_list[i].markov_node;
        }
    }
    // This should not be reached, but return NULL in case of unexpected errors
    return NULL;
}

/**
 * Receive markov_chain, generate and print random sentence out of it. The
 * sentence most have at least 2 words in it.
 * @param markov_chain
 * @param first_node markov_node to start with,
 *                   if NULL- choose a random markov_node
 * @param  max_length maximum length of chain to generate
 */
void generate_random_sequence(MarkovChain *markov_chain, MarkovNode *
first_node, int max_length){
    if (first_node == NULL) {
        first_node = get_first_random_node(markov_chain);
    }

    MarkovNode *current_node = first_node;
    int tweet_length = 0;

    while (current_node != NULL && tweet_length < max_length) {
        // Choose the next random node
        MarkovNode *next_node =
                get_next_random_node(current_node);
//
//        if (tweet_length > 0){
//            printf(" ");
//        }

        markov_chain->print_func(current_node->data);
        // Update tweet length
        tweet_length++;
        // Move to the next node
        current_node = next_node;
    }
}

/**
 * Free markov_chain and all of it's content from memory
 * @param markov_chain markov_chain to free
 */
void free_markov_chain(MarkovChain ** ptr_chain){
    if (ptr_chain == NULL || *ptr_chain == NULL) {
        return; // No valid pointer to free
    }
    // Free the database content
    MarkovChain *markov_chain = *ptr_chain;
    Node *current_node = (*ptr_chain)->database->first;
    while (current_node != NULL) {
        MarkovNode *current_markov_node =
                (MarkovNode*)(current_node->data);
        // Free data and frequencies_list in MarkovNode
        markov_chain->free_data(current_markov_node->data);
        free(current_markov_node->frequencies_list);
        // Move to the next node and free the current node
        Node *next_node = current_node->next;
        free(current_node);
        current_node = next_node;
    }
    // Free the database itself
    free((*ptr_chain)->database);
    // Free the markov_chain structure
    free(*ptr_chain);
    // Set the pointer to NULL after freeing
    *ptr_chain = NULL;
}


/**
 * Add the second markov_node to the counter list of the first markov_node.
 * If already in list, update it's counter value.
 * @param first_node
 * @param second_node
 * @return success/failure: true if the process was successful, false if in
 * case of allocation error.
 */
 bool add_node_to_counter_list(MarkovNode *first_node,
                               MarkovNode *second_node,
                               MarkovChain *markov_chain) {
    if (first_node == NULL || second_node == NULL || markov_chain==NULL) {
        return false;
    }

    // Vérifier si la liste de fréquence existe, sinon la créer
    if (first_node->frequencies_list == NULL) {
        // Allouer de la mémoire pour la liste de fréquence
        first_node->frequencies_list = malloc(sizeof(MarkovNode));
        if (first_node->frequencies_list == NULL) {
            fprintf(stdout, ALLOCATION_ERROR_MASSAGE);
            return false; // Échec d'allocation de mémoire
        }
        // Initialiser la fréquence à 1 pour le deuxième nœud
        first_node->frequencies_list[0].markov_node = NULL;
        first_node->frequencies_list[0].frequency = 0;
    }
     int i = 0;
    while (first_node->frequencies_list[i].markov_node != NULL) {
        if (first_node->frequencies_list[i].markov_node == second_node) {
            first_node->frequencies_list[i].frequency++;
            return true; // Succès
        }
        i++;
    }

    NextNodeCounter *new_list =realloc(first_node->frequencies_list,
                                       (i
                                       + 2)*
                                       sizeof(NextNodeCounter));
    if (new_list == NULL) {
        fprintf(stdout,ALLOCATION_ERROR_MASSAGE);
        return false; // Échec d'allocation de mémoire
    }
    new_list[i].markov_node=
            second_node;
    new_list[i].frequency = 1;
    new_list[i+1].markov_node=
             NULL;
    new_list[i+1].frequency = 0;
    // Mettre à jour la liste de fréquence dans le premier nœud
    first_node->frequencies_list = new_list;
    return true; // Succès
}


/**
* Check if data_ptr is in database.
 * If so, return the markov_node wrapping it in
 * the markov_chain, otherwise return NULL.
 * @param markov_chain the chain to look in its database
 * @param data_ptr the state to look for
 * @return Pointer to the Node wrapping given state,
 * NULL if state not in
 * database.
 */


Node* get_node_from_database(MarkovChain *markov_chain, void *data_ptr){
    Node *current_node = markov_chain->database->first;
    while (current_node != NULL) {
        if (markov_chain->comp_func(((MarkovNode*)(current_node->data))->data,
                                    data_ptr) == 0) {
            // Found the node with the same data, return it
            return current_node;
        }
        current_node = current_node->next;
    }

    // If data_ptr is not in the database, return NULL
    return NULL;

}

/**
* If data_ptr in markov_chain, return it's node. Otherwise, create new
 * node, add to end of markov_chain's database and return it.
 * @param markov_chain the chain to look in its database
 * @param data_ptr the state to look for
 * @return markov_node wrapping given data_ptr in given chain's database,
 * returns NULL in case of memory allocation failure.
 */
Node* add_to_database(MarkovChain *markov_chain, void *data_ptr){

    Node *existing_node = get_node_from_database(markov_chain, data_ptr);
    if (existing_node != NULL) {
        // Data is already in the database, return the existing node
        return existing_node;
    }

    // If data_ptr is not in the database, create a new node and add to end
    MarkovNode *new_markov_node = malloc(sizeof(MarkovNode));
    if (new_markov_node == NULL) {
        fprintf(stdout, ALLOCATION_ERROR_MASSAGE);
        return NULL; // Memory allocation failure
    }

    // Initialize the new MarkovNode
    new_markov_node->data = markov_chain->copy_func(data_ptr);
    if (new_markov_node->data == NULL) {
        fprintf(stdout, ALLOCATION_ERROR_MASSAGE);
        free(new_markov_node);
        return NULL; // Memory allocation failure
    }


    new_markov_node->frequencies_list = NULL; //  frequencies_list to NULL
    // Add the new MarkovNode to the end of the database
    int add_result = add(markov_chain->database,
                         new_markov_node);
    if (add_result != 0) {
        free(new_markov_node->data);
        free(new_markov_node);
        return NULL; // Error adding to the database
    }

    // Return the newly added node
    return markov_chain->database->last;
}

