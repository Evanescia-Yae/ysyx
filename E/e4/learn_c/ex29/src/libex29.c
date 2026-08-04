#include "dbg.h"
#include <ctype.h>
#include <stdio.h>

int print_a_message(const char *msg, int len) {
  printf("A STRING: ");
  for (int i = 0; msg[i] != '\0' && i < len; i++) {
    fputc(msg[i], stdout);
  }
  printf("\n");

  return 0;
}

int uppercase(const char *msg, int len) {
  int i = 0;

  // BUG: \0 termination problems
  for (i = 0; msg[i] != '\0' && i < len; i++) {
    printf("%c", toupper(msg[i]));
  }

  printf("\n");

  return 0;
}

int lowercase(const char *msg, int len) {
  int i = 0;

  // BUG: \0 termination problems
  for (i = 0; msg[i] != '\0' && i < len; i++) {
    printf("%c", tolower(msg[i]));
  }

  printf("\n");

  return 0;
}

int fail_on_purpose(const char *msg, int len) { return 1; }