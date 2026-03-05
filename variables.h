#ifndef __VARIABLES_H__
#define __VARIABLES_H__
typedef struct VariableNode {
    char *name;
    char *value;
    struct VariableNode *next;
} VariableNode;

/* Prereq: name, value are NULL terminated string, next points to a valid VariableNode or NUL
 * Return: Pointer to newly created VariableNode, or NULL if malloc fails
 */
VariableNode *create_node(char *name, char *value, VariableNode *next);


/* Prereq: name, value are NULL terminated strings
 * Return: Pointer to VariableNode if duplicate found, NULL otherwise
 */
VariableNode *check_name_duplicates(char *name, char *value);


/* Prereq: name, value are NULL terminated strings
 */
void set_variable(char *name, char *value);


/* Prereq: name is a NULL terminated string
 * Return: Pointer to value string if variable found, empty string "" if not found
 */
char *lookup_variable(char *name);


/* Prereq: input is a NULL terminated string
 * Return: Pointer to newly allocated expanded string
 */
char *expand_variables(char *input);


#endif
