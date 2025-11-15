#include "../fonction.h"
#include "minunit.h"

// Ajout d'un chemin vide
MU_TEST(test_add_path_empty_path) {
  char *path[10];
  char path_word[] = "";
  int num_paths = 0;

  add_path(path, path_word, &num_paths);

  mu_assert_string_eq("", path[0]);
  mu_assert_int_eq(1, num_paths);
}

// Ajout d'un chemin non vide
MU_TEST(test_add_path_non_empty_path) {
  char *path[10];
  char path_word[] = "/bin";
  int num_paths = 0;

  add_path(path, path_word, &num_paths);

  mu_assert_string_eq("/bin", path[0]);
  mu_assert_int_eq(1, num_paths);
}

// Ajout de plusieurs chemins
MU_TEST(test_add_path_multiple_paths) {
  char *path[10];
  char path_word1[] = "/usr/bin";
  char path_word2[] = "/usr/local/bin";
  char path_word3[] = "/bin";
  int num_paths = 0;

  add_path(path, path_word1, &num_paths);
  add_path(path, path_word2, &num_paths);
  add_path(path, path_word3, &num_paths);

  mu_assert_string_eq("/usr/bin", path[0]);
  mu_assert_string_eq("/usr/local/bin", path[1]);
  mu_assert_string_eq("/bin", path[2]);
  mu_assert_int_eq(3, num_paths);
}

// Lancement des tests sur la fonction add_path
MU_TEST_SUITE(test_add_path) {
  MU_RUN_TEST(test_add_path_empty_path);
  MU_RUN_TEST(test_add_path_non_empty_path);
  MU_RUN_TEST(test_add_path_multiple_paths);
}

int main() {
  MU_RUN_SUITE(test_add_path);
  MU_REPORT();
  return 0;
}