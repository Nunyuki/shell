#include "fonction.h"

// Stocke les différents éléments de l'input dans un tableau split
void split_input(char *input, char **split, int *split_size){

  char *word;
  char *delimiter = " \t";

  while ((word = strsep(&input, delimiter)) && *split_size < SPLIT_SIZE){

    // Vérification du caractère de fin de chaîne
    if (*word == '\0'){
      continue;
    }

    split[*split_size] = word;
    (*split_size)++;
  }

  // Elément NULL servant de condition d'arrêt
  split[*split_size] = NULL;
}

// Vérification d'une commande vide
int all_spaces(char *input){

  for (size_t i = 0; i < strlen(input); i++) {

    if (!isspace(input[i])) {
      return 0;
    }

  }

  return 1;
}

// Ajout d'un path dans le tableau de path
void add_path(char **path, char *path_word, int *num_paths){
  path[*num_paths] = path_word;
  (*num_paths)++;
}

// Vérifie si la commande existe dans le path 
int find_exec(char *command, char *path){

  if (command[0] == '\0' || path[0] == '\0') {
    return 0;
  }

  char exec[MAX_PATH_LEN];
  snprintf(exec, MAX_PATH_LEN, "%s/%s", path, command);

  return access(exec, X_OK) == 0;
}

// Recherche d'un chemin exécutable
char *find_path(char *command, int num_path, char **path){

  for (int i = 0; i < num_path; i++){

    if (find_exec(command, path[i])){
      char *path_ok = malloc(sizeof(char) * MAX_PATH_LEN);
      snprintf(path_ok, MAX_PATH_LEN, "%s/%s", path[i], command);
      return path_ok;
    }
  }
  return NULL;
}

// Vérification de la redirection
void redirection(char **split) {
  char error_message[30] = "An error has occurred\n";
  int input_redirect = 0;
  int input_file;

  for (int i = 0; split[i]; i++) {
    if (strcmp(split[i], "<") == 0) {
      input_redirect = 1;
      input_file = open(split[i + 1], O_RDONLY);

      if (input_file == -1) {

        write(STDERR_FILENO, error_message, strlen(error_message));
        /*perror("open");*/

        exit(EXIT_FAILURE);
      }

      // Suppression du symbole de redirection et de l'argument du tableau split
      split[i] = NULL;
      split[i + 1] = NULL;
      break;
    }
  }

  if (input_redirect) {
    // Redirection de l'entrée standard vers le fichier ouvert
    if (dup2(input_file, STDIN_FILENO) == -1) {

      write(STDERR_FILENO, error_message, strlen(error_message));
      /*perror("dup2");*/

      exit(EXIT_FAILURE);
    }

    close(input_file);
  }
}

// Exécution de la commande
void execute(char **split, char **path, int num_path) {
  char error_message[30] = "An error has occurred\n";
  pid_t pid = fork();

  if (pid == -1){

    write(STDERR_FILENO, error_message, strlen(error_message));
    /*error("fork");*/

    exit(EXIT_FAILURE);

  } 
  
  else if (pid == 0){
    // Recherche d'un path exécutable
    char *path_ok = find_path(split[0], num_path, path);

    // Commande ou chemin incorrect
    if (path_ok == NULL) {

      write(STDERR_FILENO, error_message, strlen(error_message));
      /*fprintf(stderr, "%s: command not found\n", split[0]);*/

      free(path_ok);
      exit(EXIT_FAILURE);
    }

    // Vérification de la redirection
    redirection(split);

    // Exécution de la commande
    execv(path_ok, split);

    write(STDERR_FILENO, error_message, strlen(error_message));
    /*perror("execv");*/
    
    free(path_ok);
    exit(EXIT_FAILURE);
  } 
  
  else {
    int status;

    if (waitpid(pid, &status, 0) == -1) {
      
      write(STDERR_FILENO, error_message, strlen(error_message));
      /*perror("waitpid");*/

      exit(EXIT_FAILURE);
    }
  }
}

// Exécution de la commande cd
void check_cd(char **split){
  char error_message[30] = "An error has occurred\n";

  // Aucun argument entré avec cd
  if (!split[1]){
    write(STDERR_FILENO, error_message, strlen(error_message));
    /*printf("Argument missing\n");*/
  }

  // Plus d'un argument entré avec cd
  else if (split[2]){
    write(STDERR_FILENO, error_message, strlen(error_message));
    /*printf("Too many arguments\n");*/
  }

  else{
    // Erreur lors de l'ouverture du répertoire
    if (chdir(split[1]) == -1){
      write(STDERR_FILENO, error_message, strlen(error_message));
      /*printf("Erreur lors de l'ouverture du répertoire\n");*/
    }

    // Ouverture du répertoire avec succès
    else{
      printf("Ouverture du dossier\n");
      char buffer[1024];
      getcwd(buffer, 1024);
      printf("Le chemin courant est : %s\n", buffer);
    }
  }
}

// Vérification de la commande utilisateur
void check(char **split, char **path, int *num_path){

  // Saisie de exit
  if (!strcmp("exit", split[0])){
    exit(0);
  }

  //Saisie de cd
  else if (strcmp("cd", split[0]) == 0){
    check_cd(split);
  }

  //Saisie de path
  else if (!strcmp("path", split[0])){

    *num_path = 0;

    for (int i = 1; split[i]; i++){
      add_path(path, split[i], num_path);
    }
  }

  // Autres commandes
  else{
    execute(split, path, *num_path);
  }
}

void dash(){
  
  //Initialisation des différentes variables du programme
  char error_message[30] = "An error has occurred\n";
  
  int run = 1;
  int num_path = 1;
  int split_size;
  size_t input_size = 0;

  char *input = NULL;

  char **split = (char **)(malloc(sizeof(char *) *SPLIT_SIZE));
  if (split == NULL){
    
    write(STDERR_FILENO, error_message, strlen(error_message));
    /*printf("Allocation error");*/

    exit(0);
  }

  char **path = (char **)(malloc(sizeof(char *) * PATH_SIZE));
  if (path == NULL){
    
    write(STDERR_FILENO, error_message, strlen(error_message));
    /*printf("Allocation Error");*/

    exit(0);
  }

  path[0] = "/bin";

  while (run){

    split_size = 0;
    printf("dash> ");

    // Lecture de l'entrée utilisateur
    if (getline(&input, &input_size, stdin) == -1){
      
      write(STDERR_FILENO, error_message, strlen(error_message));
      /*printf("Input error\n");*/

      continue;
    }

    // Cas où l'utilisateur n'entre rien dans la saisie
    if (input[0] == '\n'){
      continue;
    }

    // Suppression du caractère de saut de ligne
    input[strcspn(input, "\n")] = '\0';

    // Gestion des espaces
    if (all_spaces(input)) {
      continue;
    }
  
    // Séparation de l'entrée en différents arguments
    split_input(input, split, &split_size);

    // Lancement de la commande
    check(split, path, &num_path);
  }

  // Libération de la mémoire allouée
  free(split);
  free(path);
  free(input);
}