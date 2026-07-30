#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A Linked-list node to store each line of input
typedef struct Node {
    char *line;
    struct Node *next;
} Node;

int main(int argc, char *argv[]) {
    FILE *input; // Pointer to the input file
    FILE *output; // Pointer to the output file
    char *line = NULL; // Pointer to store each line 
    size_t len = 0; // Size of the line buffer
    Node *head = NULL; // Pointer to the head of the linked list

    // Case if there are more than the allowed amount of arguments
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        return 1;
    }
    // Case if there are no arguments besides the program name
    if (argc == 1) {
        input = stdin;
        output = stdout;

    } else if (argc == 2) { // Case if there is one argument
        input = fopen(argv[1], "r");
        if (input == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            return 1;
        }

        output = stdout;

    } else { // Case if there are two arguments
        input = fopen(argv[1], "r");
        if (input == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            return 1;
        }
        if (strcmp(argv[1], argv[2]) == 0) {
            fprintf(stderr, "Input and output file must differ\n");
            fclose(input);
            return 1;
        }

        output = fopen(argv[2], "w");
        if (output == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            fclose(input);
            return 1;
        }
    }
    // While loop to read each line from the input and store it in the front of the list thus reversing it
    while (getline(&line, &len, input) != -1) {
        Node *new_node = malloc(sizeof(Node));

        if (new_node == NULL) {
            fprintf(stderr, "malloc failed\n");
            return 1;
        }
        new_node->line = line;
        new_node->next = head;
        head = new_node;
        line = NULL;
        len = 0;
        }

    Node *current = head; 
    // While loop to print each line in reverse order
    while (current != NULL) {
        fprintf(output, "%s", current->line);

        size_t line_length = strlen(current->line);

        if (current->next != NULL &&
            (line_length == 0 || current->line[line_length - 1] != '\n')) {
            fprintf(output, "\n");
        }

        current = current->next;
    }
    current = head;
    // While loop to free the memory allocated for each node
    while (current != NULL) {
        Node *next = current->next;
        free(current->line);
        free(current);
        current = next;
    }
    // Freeing the memory allocated for the line buffer
    free(line); 
    // Closing the input and output files
    if (output != stdout) {
        fclose(output);
    }
    if (input != stdin) {
        fclose(input);
    }

    return 0;
}