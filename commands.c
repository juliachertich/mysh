#include <stddef.h>
#include <unistd.h>
#include <sys/types.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "io_helpers.h"

char *expand_dots(char *path) {

    char *path_str = malloc(MAX_STR_LEN*10);
    path_str[0] = '\0';

    int all_dots = 1;
    for (size_t i = 0; i < strlen(path); i++) {
        if (path[i] != '.') {
            all_dots = 0;
        }
    }

    if (all_dots && strlen(path) > 2 ) {
        int path_len = strlen(path) -1;
        for (int i = 1; i < path_len; i++) {
            strcat(path_str, "../");
        }
	return path_str;
    }


    free(path_str);
    return path;

}

int change_dir(char *path) {
    if (path == NULL) {
        return chdir(getenv("HOME"));
    }

    char *path_str = expand_dots(path);
    int result = chdir(path_str);

    if (path_str != path) {
        free(path_str);
    }

    return result;
}



int handle_ls(char *path, int show_hidden, char *filter, int recursive, int max_depth, int curr_depth) {
    char *expanded_path = expand_dots(path);

    DIR *dir = opendir(expanded_path);
    
    struct dirent *entry;

    if (dir == NULL) {
        if (expanded_path != path) free(expanded_path);
        return -1;
    }



    char subpath[1500];

    while ((entry = readdir(dir)) != NULL) {
        if (!show_hidden && entry->d_name[0] == '.' && strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            continue;
        } if (filter != NULL && strstr(entry->d_name, filter) == NULL) {
            continue;
        }
        printf("%s\n", entry->d_name);
        fflush(stdout);
        if (recursive && entry->d_type == DT_DIR && strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            if (max_depth == -1 || curr_depth < max_depth) {
                snprintf(subpath, 1500, "%s/%s", path, entry->d_name);
                handle_ls(subpath, show_hidden, filter, recursive, max_depth, curr_depth + 1 );

            }
        }


    }
    closedir(dir);
    if (expanded_path != path){ free(expanded_path); }
    return 0;

}

int handle_wc(char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        return -1;
    }
    int word_count = 0;
    int char_count = 0;
    int new_line_count = 0;
    char *token_arr[MAX_STR_LEN] = {NULL};

    char buffer[2040];

    while (fgets(buffer, 2040, file)) {

        new_line_count++;
        for (char *p = buffer; *p != '\0'; p++) {
              char_count++;

        }
        word_count += tokenize_input(buffer, token_arr);

    }
    fprintf(stdout, "word count %d\n", word_count);
    fprintf(stdout, "character count %d\n", char_count);
    fprintf(stdout, "newline count %d\n", new_line_count);
    fflush(stdout);
    fclose(file);
    return 0;

}
int handle_cat(char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        return -1;
    }
    char buffer[1024];
    while (fgets(buffer, 1024, file)) {
        fprintf(stdout, "%s", buffer);
    }
    fflush(stdout);
    fclose(file);
    return 0;
}

