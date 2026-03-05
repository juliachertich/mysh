#ifndef __COMMANDS_H__
#define __COMMANDS_H__

int change_dir(char *path);
int handle_ls(char *path, int show_hidden, char *filter, int recursive, int max_depth, int curr_depth);
char *expand_dots(char *path);
int handle_wc(char *file_name);
int handle_cat(char *file_name);

#endif