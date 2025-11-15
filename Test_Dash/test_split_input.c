#include "../fonction.h"
#include "minunit.h"

// Entrée d'une commande normal
MU_TEST(test_split_input_normal) {
  char input[] = "cd ../..";
  char *split[SPLIT_SIZE];
  int split_size = 0;

  split_input(input, split, &split_size);

  mu_assert_string_eq("cd", split[0]);
  mu_assert_string_eq("../..", split[1]);
  mu_assert_string_eq(NULL, split[2]);
  mu_assert_int_eq(2, split_size);
}

// Entrée d'une commande ne comportant que des espaces
MU_TEST(test_split_input_only_spaces) {
  char input[] = "        ";
  char *split[SPLIT_SIZE];
  int split_size = 0;

  split_input(input, split, &split_size);
  mu_assert_string_eq(NULL, split[0]);
  mu_assert_int_eq(0, split_size);
}

// Entrée d'une commande ne comportant que des tabulations
MU_TEST(test_split_input_only_tabs) {
  char input[] = "\t\t\t\t\t";
  char *split[SPLIT_SIZE];
  int split_size = 0;

  split_input(input, split, &split_size);
  mu_assert_string_eq(NULL, split[0]);
  mu_assert_int_eq(0, split_size);
}

// Entrée d'une commande ne comportant que des espaces et tabulations
MU_TEST(test_split_input_spaces_and_tabs) {
  char input[] = " \t    \t\t  \t  \t ";
  char *split[SPLIT_SIZE];
  int split_size = 0;

  split_input(input, split, &split_size);
  mu_assert_string_eq(NULL, split[0]);
  mu_assert_int_eq(0, split_size);
}

// Entrée d'aucune commande
MU_TEST(test_split_input_no_input) {
  char input[] = "";
  char *split[SPLIT_SIZE];
  int split_size = 0;

  split_input(input, split, &split_size);
  mu_assert_string_eq(NULL, split[0]);
  mu_assert_int_eq(0, split_size);
}

// Entrée d'une commande comportant des surplus d'espaces
MU_TEST(test_split_input_with_spaces_and_words) {
  char input[] = "    ls   -l        -all   ";
  char *split[SPLIT_SIZE];
  int split_size = 0;

  split_input(input, split, &split_size);
  mu_assert_string_eq("ls", split[0]);
  mu_assert_string_eq("-l", split[1]);
  mu_assert_string_eq("-all", split[2]);
  mu_assert_string_eq(NULL, split[3]);
  mu_assert_int_eq(3, split_size);
}

// Entrée d'une commande comportant des tabulations
MU_TEST(test_split_input_tabs_and_words) {
  char input[] = "\t\t\tman\t\t\tpwd\t\t\t\t\t";
  char *split[SPLIT_SIZE];
  int split_size = 0;

  split_input(input, split, &split_size);
  mu_assert_string_eq("man", split[0]);
  mu_assert_string_eq("pwd", split[1]);
  mu_assert_string_eq(NULL, split[2]);
  mu_assert_int_eq(2, split_size);
}

// Entrée d'une commande comportant des surplus d'espaces et des tabulations
MU_TEST(test_split_input_with_spaces_tabs_and_words) {
  char input[] = " \t\t  wc\t\t  \t-l  \t \t< \t file.txt\t\t";
  char *split[SPLIT_SIZE];
  int split_size = 0;

  split_input(input, split, &split_size);

  mu_assert_string_eq("wc", split[0]);
  mu_assert_string_eq("-l", split[1]);
  mu_assert_string_eq("<", split[2]);
  mu_assert_string_eq("file.txt", split[3]);
  mu_assert_string_eq(NULL, split[4]);
  mu_assert_int_eq(4, split_size);
}

// Lancement des test sur la fonction split input
MU_TEST_SUITE(test_split_input) {
  MU_RUN_TEST(test_split_input_normal);
  MU_RUN_TEST(test_split_input_only_spaces);
  MU_RUN_TEST(test_split_input_only_tabs);
  MU_RUN_TEST(test_split_input_no_input);
  MU_RUN_TEST(test_split_input_spaces_and_tabs);
  MU_RUN_TEST(test_split_input_with_spaces_and_words);
  MU_RUN_TEST(test_split_input_tabs_and_words);
  MU_RUN_TEST(test_split_input_with_spaces_tabs_and_words);
}

int main() {
  MU_RUN_SUITE(test_split_input);
  MU_REPORT();
  return 0;
}