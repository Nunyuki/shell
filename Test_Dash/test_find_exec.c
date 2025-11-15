#include "../fonction.h"
#include "minunit.h"


// Vérification si la commande existe dans le path
MU_TEST(test_find_exec_command_exists) {
  char command[] = "ls";
  char path[] = "/bin";

  int result = find_exec(command, path);

  mu_assert_int_eq(1, result);
}

// Vérification si la commande n'existe pas dans le path
MU_TEST(test_find_exec_command_does_not_exist) {
  char command[] = "foo";
  char path[] = "/bin";

  int result = find_exec(command, path);

  mu_assert_int_eq(0, result);
}

// Vérification avec un path vide
MU_TEST(test_find_exec_empty_path) {
  char command[] = "ls";
  char path[] = "";

  int result = find_exec(command, path);

  mu_assert_int_eq(0, result);
}

// Vérification avec une commande vide
MU_TEST(test_find_exec_empty_command) {
  char command[] = "";
  char path[] = "/user/bin";

  int result = find_exec(command, path);

  mu_assert_int_eq(0, result);
}

// Vérification avec un path et une commande vides
MU_TEST(test_find_exec_empty_path_and_command) {
  char command[] = "";
  char path[] = "";

  int result = find_exec(command, path);

  mu_assert_int_eq(0, result);
}

// Lancement des tests sur la fonction find_exec
MU_TEST_SUITE(test_find_exec) {
  MU_RUN_TEST(test_find_exec_command_exists);
  MU_RUN_TEST(test_find_exec_command_does_not_exist);
  MU_RUN_TEST(test_find_exec_empty_path);
  MU_RUN_TEST(test_find_exec_empty_command);
  MU_RUN_TEST(test_find_exec_empty_path_and_command);
}

int main() {
  MU_RUN_SUITE(test_find_exec);
  MU_REPORT();
  return 0;
}