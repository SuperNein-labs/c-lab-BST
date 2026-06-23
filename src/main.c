// gcc -o tree main.c tree.c vector.c tree_stack.c int_stack.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"

#define MAX_INPUT_LEN 256

static void print_help(void)
{
    printf("\nCommand list:\n");
    printf("  insert <N>    - add value N\n");
    printf("  remove <N>    - delete value N\n");
    printf("  level         - return level of max width\n");
    printf("  print         - print tree\n");
    printf("  help          - print command list\n");
    printf("  exit          - close interface\n\n");
}

int main(void)
{
    tree root = tree_create_empty();
    char input[MAX_INPUT_LEN];

    printf("=== BST Terminal Interface ===\n");
    printf("Enter 'help' for command list.\n\n");

    while (1)
    {
        printf("> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\n");
            break;
        }

        input[strcspn(input, "\n")] = '\0';
        if (input[0] == '\0')
            continue;

        char command[32] = {0};
        int value = 0;
        int args_num = sscanf(input, "%31s %d", command, &value);

        if (strcmp(command, "exit") == 0)
        {
            break;
        }
        else if (strcmp(command, "help") == 0)
        {
            print_help();
        }
        else if (strcmp(command, "insert") == 0)
        {
            if (args_num < 2)
            {
                printf("Enter value for insert\n");
                continue;
            }
            if (tree_insert(&root, value))
            {
                printf("Value %d inserted\n", value);
            }
            else
            {
                printf("Value %d already exists\n", value);
            }
        }
        else if (strcmp(command, "remove") == 0)
        {
            if (args_num < 2)
            {
                printf("Enter value for remove\n");
                continue;
            }
            if (tree_remove(&root, value))
            {
                printf("Value %d removed\n", value);
            }
            else
            {
                printf("Value %d not found\n", value);
            }
        }
        else if (strcmp(command, "level") == 0)
        {
            int level = tree_max_level(root);

            if (level == -1)
            {
                printf("Tree is empty\n");
                continue;
            }
            printf("%d\n", level);
        }
        else if (strcmp(command, "print") == 0)
        {
            printf("\n------ Tree ------\n");
            tree_print(root);
            printf("------------------\n\n");
        }
        else
        {
            printf("Unknown command: '%s'. Enter 'help' for command list.\n", command);
        }
    }

    tree_destroy(root);

    return 0;
}