#include "dbg.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_DATA 100

typedef enum EyeColor {
  BLUE_EYES,
  GREEN_EYES,
  BROWN_EYES,
  BLACK_EYES,
  OTHER_EYES
} EyeColor;

const char *EYE_COLOR_NAMES[] = {"Blue", "Green", "Brown", "Black", "Other"};

typedef struct Person {
  int age;
  char first_name[MAX_DATA];
  char last_name[MAX_DATA];
  EyeColor eyes;
  float income;
} Person;

void trim_space(char *dst, char *src, int src_len) {
  int i = 0, j = 0;
  for (; src[i] != '\0' && i < src_len; i++) {
    if (!isspace(src[i])) {
      dst[j] = src[i];
      j++;
    }
  }
  dst[j] = '\0';
}

int read_file(char *name, char *buf, int max_len) {
  FILE *file = freopen(name, "r", stdin);
  check(file != NULL, "Failed to open file.");
  int i;
  for (i = 0; i < max_len; i++) {
    if (scanf("%c", buf + i) != 1) {
      break;
    }
  }
  buf[i] = '\0';
  return 0;
error:
  return -1;
}

int main(int argc, char *argv[]) {
  Person you = {.age = 0};
  int i = 0;
  char *in = NULL;
  char tmp[MAX_DATA];

  printf("What's your First Name? ");
  in = fgets(tmp, MAX_DATA - 1, stdin);
  check(in != NULL, "Failed to read first name.");
  trim_space(you.first_name, tmp, MAX_DATA - 1);

  printf("What's your Last Name? ");
  in = fgets(tmp, MAX_DATA - 1, stdin);
  check(in != NULL, "Failed to read last name.");
  trim_space(you.last_name, tmp, MAX_DATA - 1);

  printf("How old are you? ");
  in = fgets(tmp, MAX_DATA - 1, stdin);
  check(in != NULL, "Failed to read age.");
  you.age = atoi(tmp);
  check(you.age > 0, "You have to enter a valid number.");

  printf("What color are your eyes:\n");
  for (i = 0; i <= OTHER_EYES; i++) {
    printf("%d) %s\n", i + 1, EYE_COLOR_NAMES[i]);
  }
  printf("> ");

  int eyes = -1;
  in = fgets(tmp, MAX_DATA - 1, stdin);
  check(in != NULL, "Failed to read your option.");
  eyes = atoi(tmp);
  check(eyes > 0, "You have to enter a valid number.");

  you.eyes = eyes - 1;
  check(you.eyes <= OTHER_EYES && you.eyes >= 0,
        "Do it right, that's not an option.");

  printf("How much do you make an hour? ");
  in = fgets(tmp, MAX_DATA - 1, stdin);
  check(in != NULL, "Failed to read your income.");
  you.income = atof(tmp);
  check(you.income > 0, "You have to enter a valid number.");

  printf("----- RESULTS -----\n");

  printf("First Name: %s\n", you.first_name);
  printf("Last Name: %s\n", you.last_name);
  printf("Age: %d\n", you.age);
  printf("Eyes: %s\n", EYE_COLOR_NAMES[you.eyes]);
  printf("Income: %f\n", you.income);

  char buf[MAX_DATA];
  if (read_file("ex1.c", buf, MAX_DATA - 1) != -1) {
    printf("%s\n", buf);
  }
  return 0;

error:
  return -1;
}