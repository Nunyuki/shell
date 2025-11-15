#include "../fonction.h"
#include "minunit.h"

// Recherche d'un path qui exécute une commande
MU_TEST(test_find_path_existing_command) {
  char *command = "ls";
  int num_path = 3;
  char *path[] = { "usr/bin", "/bin", "/usr/local/bin" };

  char *result = find_path(command, num_path, path);

  mu_assert_string_eq("/bin/ls", result);

  free(result);
}

// Exécution d'une commande inexistante
MU_TEST(test_find_path_nonexistent_command) {
  char *command = "foo";
  int num_path = 3;
  char *path[] = { "/usr/bin", "/bin", "/usr/local/bin" };

  char *result = find_path(command, num_path, path);

  mu_assert_string_eq(NULL, result);
  free(result);
}

// Exécution d'aucune commande et path
MU_TEST(test_find_path_empty_path_and_command) {
  char *command = "";
  int num_path = 0;
  char **path = NULL;

  char *result = find_path(command, num_path, path);

  mu_assert_string_eq(NULL, result);
  free(result);
}

// Exécution d'aucune commande avec un path
MU_TEST(test_find_path_empty_command_existing_path) {
  char *command = "";
  int num_path = 3;
  char *path[] = { "/usr/bin", "/bin", "/usr/local/bin" };

  char *result = find_path(command, num_path, path);

  mu_assert_string_eq(NULL, result);
  free(result);
}

// Exécution d'aucun path et d'une commande
MU_TEST(test_find_path_empty_path_and_existing_command) {
  char *command = "ls";
  int num_path = 0;
  char **path = NULL;

  char *result = find_path(command, num_path, path);

  mu_assert_string_eq(NULL, result);
  free(result);
}

MU_TEST_SUITE(test_find_path) {
  MU_RUN_TEST(test_find_path_existing_command);
  MU_RUN_TEST(test_find_path_nonexistent_command);
  MU_RUN_TEST(test_find_path_empty_path_and_command);
  MU_RUN_TEST(test_find_path_empty_command_existing_path);
  MU_RUN_TEST(test_find_path_empty_path_and_existing_command);
}

int main() {
  MU_RUN_SUITE(test_find_path);
  MU_REPORT();
  return 0;
}