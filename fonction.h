#ifndef FONCTION_H
#define FONCTION_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <ctype.h>
#include <fcntl.h>

#define SPLIT_SIZE 10 // longueur maximale de la ligne de commande
#define PATH_SIZE 10 // nombre maximum d'arguments dans une commande
#define MAX_PATH_LEN 20

// Message d'erreur
extern char error_message[30];
extern int input_redirect;
extern int input_file;

void split_input(char *input, char **split, int *split_size);
int all_spaces(char *input);

void check(char **split, char **path, int *num_path);
void check_cd(char **split);
void add_path(char **path, char *path_word, int *num_paths);
void execute(char **split, char **path, int num_path);
char *find_path(char *command, int num_path, char **path);
int find_exec(char *command, char* path);
void redirection(char **split);

void dash();

#endif