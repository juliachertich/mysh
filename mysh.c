#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "builtins.h"
#include "io_helpers.h"
#include "variables.h"
#include "commands.h"



// You can remove __attribute__((unused)) once argc and argv are used.
int main(__attribute__((unused)) int argc, 
         __attribute__((unused)) char* argv[]) {
    char *prompt = "mysh$ ";

    char input_buf[MAX_STR_LEN + 1];
    input_buf[MAX_STR_LEN] = '\0';
    char *token_arr[MAX_STR_LEN] = {NULL};

    while (1) {
        // Prompt and input tokenization

        // Display the prompt via the display_message function.
        display_message(prompt);


        int ret = get_input(input_buf);


        char *expanded = expand_variables(input_buf);

        size_t token_count = tokenize_input(expanded, token_arr);


        // truncate tokens too long
        for (size_t i = 0; i < token_count; i++) {
            if (strlen(token_arr[i]) > MAX_STR_LEN) {
                token_arr[i][MAX_STR_LEN] = '\0';
            }
        }



        // Clean exit
        if (ret != -1 && (token_count == 0 || (strcmp("exit", token_arr[0]) == 0))) {
            free(expanded);
            break;
        }

        if (strcmp("cd", token_arr[0]) == 0) {
            if (change_dir(token_arr[1]) == -1) {
                display_error("ERROR: Invalid path ", token_arr[1]);
            }

            free(expanded);
            continue;
        }

        if (strcmp("ls", token_arr[0]) == 0) {
            char *path = ".";
            int show_hidden = 0;
            char *filter = NULL;
            int recursive = 0;
            char *depth = NULL;
            int max_depth = -1;

            for (int i =1; token_arr[i] != NULL; i++) {
                if (token_arr[i][0] != '-') {
                    path = token_arr[i];
                } else if (strcmp("--a", token_arr[i]) == 0) {
                    show_hidden = 1;
                } else if (strcmp("--f", token_arr[i]) == 0) {
                    filter = token_arr[i + 1];
                    i++;
                } else if (strcmp("--d", token_arr[i]) == 0) {
                    depth = token_arr[i + 1];
                    i++;
                    if (depth!= NULL) {
                        max_depth = atoi(depth);
                    }else {
                        max_depth = -1;
                    }
                } else if (strcmp("--rec", token_arr[i]) == 0) {
                    recursive = 1;
                }
            }


	        if (depth!= NULL && recursive == 0) {
		        display_error("ERROR: Invalid path", token_arr[1]);
			free(expanded);
			continue;
	        }

            if (handle_ls(path, show_hidden, filter, recursive, max_depth, 0) == -1) {
                display_error("ERROR: Invalid path", token_arr[1]);
            }

            free(expanded);
            continue;
        }


        if (strcmp("cat", token_arr[0]) == 0) {
            if (token_arr[1] == NULL) {
                display_error("ERROR: No input source provided", NULL);
		free(expanded);
            	continue;
            }
            if (handle_cat(token_arr[1]) == -1) {
                display_error("ERROR: Cannot open file", NULL);
            }

            free(expanded);
            continue;
        }

        if (strcmp("wc", token_arr[0]) == 0) {
            if (token_arr[1] == NULL) {
                display_error("ERROR: No input source provided", NULL);
		free(expanded);
            	continue;
            }
            if (handle_wc(token_arr[1]) == -1) {
                display_error("ERROR: Cannot open file", NULL);
            }

            free(expanded);
            continue;
        }



        // Check for assignment statement
        char *p = strchr(token_arr[0], '=');

        if (p != NULL) {
            *p = '\0';
            char *name = token_arr[0];
            char *value = p+1;
            if (!isalpha(name[0])) {
                display_error("ERROR: Variable name must start with a letter ", name);
                free(expanded);
                continue;
            }

            int invalid = 1;
            for (size_t i=0; i<strlen(token_arr[0]); i++) {
                if (!isalpha(name[i]) && !isdigit(name[i]) && name[i] != '_') {
                    display_error("ERROR: Cannot have special symbols ", token_arr[0]);
                    invalid = 0;
                    break;
                }
            }

            if (!invalid) {
                free(expanded);
                continue;
            }

            set_variable(name, value);
            free(expanded);
            continue;
        }




        // Command execution
        if (token_count >= 1) {
            bn_ptr builtin_fn = check_builtin(token_arr[0]);
            if (builtin_fn != NULL) {
                ssize_t err = builtin_fn(token_arr);
                if (err == - 1) {
                    display_error("ERROR: Builtin failed: ", token_arr[0]);
                }
            } else {
                display_error("ERROR: Unknown command: ", token_arr[0]);
            }
        }

        free(expanded);
    }


    return 0;
}
