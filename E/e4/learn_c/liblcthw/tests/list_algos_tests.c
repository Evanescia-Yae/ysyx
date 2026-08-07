#include "minunit.h"
#include <assert.h>
#include <lcthw/list.h>
#include <lcthw/list_algos.h>
#include <locale.h>
#include <stddef.h>
#include <string.h>
#include <time.h>

char *values[] = {"XXXX", "1234", "abcd", "xjvef", "NDSS"};
#define NUM_VALUES 5

List *create_words() {
  int i = 0;
  List *words = List_create();

  for (i = 0; i < NUM_VALUES; i++) {
    List_push(words, values[i]);
  }

  return words;
}

int is_sorted(List *words) {
  LIST_FOREACH(words, first, next, cur) {
    if (cur->next && strcmp(cur->value, cur->next->value) > 0) {
      debug("%s %s", (char *)cur->value, (char *)cur->next->value);
      return 0;
    }
  }

  return 1;
}

char *test_bubble_sort() {
  List *words = create_words();

  // should work on a list that needs sorting
  int rc = List_bubble_sort(words, (List_compare)strcmp);
  mu_assert(rc == 0, "Bubble sort failed.");
  mu_assert(is_sorted(words), "Words are not sorted after bubble sort.");

  // should work on an already sorted list
  rc = List_bubble_sort(words, (List_compare)strcmp);
  mu_assert(rc == 0, "Bubble sort of already sorted failed.");
  mu_assert(is_sorted(words), "Words should be sort if already bubble sorted.");

  List_destroy(words);

  // should work on an empty list
  words = List_create();
  rc = List_bubble_sort(words, (List_compare)strcmp);
  mu_assert(rc == 0, "Bubble sort failed on empty list.");
  mu_assert(is_sorted(words), "Words should be sorted if empty.");

  rc = List_insert_sorted(words, values[0], (List_compare)strcmp);
  mu_assert(rc == 0, "Insert failed on words.");
  mu_assert(is_sorted(words), "Should still be sorted after insertion.");

  List_destroy(words);

  return NULL;
}

char *test_merge_sort() {
  List *words = create_words();
  List *double_words = List_concat(words, words);

  // should work on a list that needs sorting
  int rc = List_merge_sort(words, (List_compare)strcmp);
  mu_assert(rc == 0, "Merge sort failed.");
  mu_assert(is_sorted(words), "Words are not sorted after merge sort.");

  rc = List_merge_sort(words, (List_compare)strcmp);
  mu_assert(rc == 0, "Merge sort of already sorted failed.");
  mu_assert(is_sorted(words), "Should still be sorted after merge sort.");

  rc = List_merge_sort(double_words, (List_compare)strcmp);
  mu_assert(rc == 0, "Merge sort failed on double words.");
  mu_assert(is_sorted(double_words), "Double words are not sorted.");

  rc = List_insert_sorted(words, values[0], (List_compare)strcmp);
  mu_assert(rc == 0, "Insert failed on words.");
  mu_assert(is_sorted(words), "Should still be sorted after insertion.");

  List_destroy(double_words);
  List_destroy(words);
  return NULL;
}

#define FUZZ_LEN 50
size_t fuzz_num = 1000;

char **fuzz_gen() {
  static const char charset[] = "abcdefghijklmnopqrstuvwxyz"
                                "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                "0123456789";
  static const int size = sizeof(charset) - 1;
  char **res = calloc(fuzz_num, sizeof(char *));
  for (size_t i = 0; i < fuzz_num; i++) {
    res[i] = calloc(FUZZ_LEN, sizeof(char));
    for (int j = 0; j < FUZZ_LEN - 1; j++) {
      int key = rand() % size;
      res[i][j] = charset[key];
    }
    res[i][FUZZ_LEN - 1] = '\0';
  }
  return res;
}

typedef int (*sort_algo)(List *, List_compare);

struct timediff {
  long diff_sec;
  long diff_nsec;
};

struct timediff *List_perf_test(char **test_set, sort_algo sort) {
  struct timediff *res = calloc(1, sizeof(struct timediff));
  struct timespec start, end;
  List *test_list = List_from_array((void **)test_set, fuzz_num);
  clock_gettime(CLOCK_MONOTONIC, &start);
  for (size_t i = 0; i < fuzz_num; i++) {
    sort(test_list, (List_compare)strcmp);
  }
  clock_gettime(CLOCK_MONOTONIC, &end);

  res->diff_sec = end.tv_sec - start.tv_sec;
  res->diff_nsec = end.tv_nsec - start.tv_nsec;
  if (res->diff_nsec < 0) {
    res->diff_sec -= 1;
    res->diff_nsec += 1000000000;
  }
  return res;
}

char *test_perf() {
  setlocale(LC_NUMERIC, "");
  FILE *csv = fopen("perf.csv", "w");
  if (!csv) {
    perror("Failed to open csv file.");
    return NULL;
  }
  fprintf(csv, "data_size,bubble,merge\n");
  size_t fuzz_nums[] = {5, 10, 50, 100, 200, 500, 1000, 2000};
  struct timediff *res1 = NULL;
  struct timediff *res2 = NULL;
  for (int i = 0; i < 8; i++) {
    fuzz_num = fuzz_nums[i];
    char **test_set1 = fuzz_gen();
    char **test_set2 = fuzz_gen();

    res1 = List_perf_test(test_set1, List_bubble_sort);
    res2 = List_perf_test(test_set2, List_merge_sort);

    long bubble_us = res1->diff_sec * 1000000 + res1->diff_nsec / 1000;
    long merge_us = res2->diff_sec * 1000000 + res2->diff_nsec / 1000;
    fprintf(csv, "%lu,%ld,%ld\n", fuzz_num, bubble_us, merge_us);
  }

  free(res1);
  free(res2);
  fclose(csv);
  return NULL;
}

char *all_tests() {
  mu_suite_start();

  mu_run_test(test_bubble_sort);
  mu_run_test(test_merge_sort);

  mu_run_test(test_perf);

  return NULL;
}

RUN_TESTS(all_tests);