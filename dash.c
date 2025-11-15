#include "fonction.h"

int main(int argc, char *argv[] __attribute__((unused))){

  char error_message[30] = "An error has occurred\n";

  // Gestion du nombre d'arguments lors de l'exécution
  if (argc > 1){
    write(STDERR_FILENO, error_message, strlen(error_message));

    /*printf("Too many arguments\n");
    printf("Command: %s\n", argv[0]);*/

    exit(EXIT_FAILURE);
  }

  dash();
}