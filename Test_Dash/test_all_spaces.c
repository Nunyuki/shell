#include "../fonction.h"
#include "minunit.h"

// Vérification d'une chaîne vide
MU_TEST(test_all_spaces_empty_string) {
  char input[] = "";
  mu_assert_int_eq(1, all_spaces(input));
}

// Vérification d'une chaîne ne comportant que des espaces
MU_TEST(test_all_spaces_only_spaces) {
  char input[] = "        ";
  mu_assert_int_eq(1, all_spaces(input));
}

// Vérification d'une chaîne ne comportant que des tabulations
MU_TEST(test_all_spaces_only_tabs) {
  char input[] = "\t\t\t\t\t";
  mu_assert_int_eq(1, all_spaces(input));
}

// Vérification d'une chaîne comportant des espaces et des tabulations
MU_TEST(test_all_spaces_spaces_and_tabs) {
  char input[] = " \t    \t\t  \t  \t ";
  mu_assert_int_eq(1, all_spaces(input));
}

// Vérification d'une chaîne comportant des caractères autres que des espaces ou des tabulations
MU_TEST(test_all_spaces_with_non_space_characters) {
  char input[] = "mkdir dossier";
  mu_assert_int_eq(0, all_spaces(input));
}

// Lancement des tests sur la fonction all_spaces
MU_TEST_SUITE(test_all_spaces) {
  MU_RUN_TEST(test_all_spaces_empty_string);
  MU_RUN_TEST(test_all_spaces_only_spaces);
  MU_RUN_TEST(test_all_spaces_only_tabs);
  MU_RUN_TEST(test_all_spaces_spaces_and_tabs);
  MU_RUN_TEST(test_all_spaces_with_non_space_characters);
}

int main() {
  MU_RUN_SUITE(test_all_spaces);
  MU_REPORT();
  return 0;
}