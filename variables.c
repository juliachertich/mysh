#include "variables.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "io_helpers.h"


VariableNode *var_head = NULL;

VariableNode *create_node(char *name, char *value, VariableNode *next) {
    VariableNode *node = malloc(sizeof(VariableNode));
    node->name = malloc(strlen(name) + 1);
    strcpy(node->name, name);
    node->value = malloc(strlen(value) + 1);
    strcpy(node->value, value);
    node->next = next;
    return node;
}

VariableNode *check_name_duplicates(char *name, char *value) {
    VariableNode *curr = var_head;
    while (curr != NULL && strcmp(curr->name, name) != 0) {
        curr = curr->next;
    }
    if (curr == NULL) {
        return NULL;
    }
    free(curr->value);

    curr->value = malloc(strlen(value) + 1);
    strcpy(curr->value, value);
    return curr;
}

void set_variable(char *name, char *value) {
    VariableNode *duplicated_node = check_name_duplicates(name, value);
    if (duplicated_node != NULL) {
        return;
    }
    VariableNode *new_node = create_node(name, value, var_head);
    var_head = new_node;
}

char *lookup_variable(char *name) {
    VariableNode *curr = var_head;
    while (curr != NULL && strcmp(curr->name, name) != 0) {
        curr = curr->next;
    }
    if (curr == NULL) {
        return "";
    }
    return curr->value;

}

char *expand_variables(char *input) {
    char *expanded = malloc(MAX_STR_LEN * 10);
    int expanded_index = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == '$') {
            // calculate the length of the variable name not containing delimiters
            int name_len = strcspn(&input[i+1], " \t\n$");
            char var_name[129];
            strncpy(var_name, &input[i+1], name_len);
            var_name[name_len] = '\0';

            // look up the value
            char *var_value = lookup_variable(var_name);
            strcpy(&expanded[expanded_index], var_value);
            expanded_index += strlen(var_value);
            i+= name_len;
        } else {
            expanded[expanded_index++] = input[i];
        }
    }
    expanded[expanded_index] = '\0';
    return expanded;
}
