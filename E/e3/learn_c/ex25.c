#include "dbg.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_DATA 100

int read_string(char **out_string, int max_buffer) {
  *out_string = calloc(1, max_buffer + 1);
  check_mem(*out_string);

  int i;
  for (i = 0; i < max_buffer; i++) {
    char tmp = fgetc(stdin);
    if (tmp == '\0' || tmp == '\n') {
      break;
    }
    *(*out_string + i) = tmp;
  }
  *(*out_string + i) = '\0';

  return 0;

error:
  if (*out_string)
    free(*out_string);
  *out_string = NULL;
  return -1;
}

int read_int(int *out_int) {
  char *input = NULL;
  int rc = read_string(&input, MAX_DATA);
  check(rc == 0, "Failed to read number.");

  *out_int = atoi(input);

  free(input);
  return 0;

error:
  if (input)
    free(input);
  return -1;
}

int read_scan(const char *fmt, ...) {
  int i = 0;
  int rc = 0;
  int *out_int = NULL;
  char *out_char = NULL;
  char **out_string = NULL;
  int max_buffer = 0;

  va_list argp;
  va_start(argp, fmt);

  for (i = 0; fmt[i] != '\0'; i++) {
    if (fmt[i] == '%') {
      i++;
      switch (fmt[i]) {
      case '\0':
        sentinel("Invalid format, you ended with %%.");
        break;

      case 'd':
        out_int = va_arg(argp, int *);
        rc = read_int(out_int);
        check(rc == 0, "Failed to read int.");
        break;

      case 'c':
        out_char = va_arg(argp, char *);
        *out_char = fgetc(stdin);
        break;

      case 's':
        max_buffer = va_arg(argp, int);
        out_string = va_arg(argp, char **);
        rc = read_string(out_string, max_buffer);
        check(rc == 0, "Failed to read string.");
        break;

      default:
        sentinel("Invalid format.");
      }
    } else {
      fgetc(stdin);
    }

    check(!feof(stdin) && !ferror(stdin), "Input error.");
  }

  va_end(argp);
  return 0;

error:
  va_end(argp);
  return -1;
}

void print_string(char *out_string, int max_buffer) {
  int i;
  for (i = 0; out_string[i] != '\0' && i < max_buffer; i++) {
    fputc(out_string[i], stdout);
  }
}

void print_int(int out_int) {
  if (out_int == 0) {
    return;
  }
  if (out_int < 10) {
    if (out_int < 0) {
      fputc('-', stdout);
    }
    fputc(out_int + '0', stdout);
    return;
  }
  print_int(out_int / 10);
  fputc(out_int % 10 + '0', stdout);
}

int print(const char *fmt, ...) {
  int out_int = 0;
  char out_char = ' ';
  char *out_string = NULL;
  va_list argp;
  va_start(argp, fmt);

  for (int i = 0; fmt[i] != '\0'; i++) {
    if (fmt[i] == '%') {
      i++;
      switch (fmt[i]) {
      case '\0':
        sentinel("Invalid format, you ended with a %%");
        break;
      case 'd':
        out_int = va_arg(argp, int);
        print_int(out_int);
        break;
      case 'c':
        out_char = (char)va_arg(argp, int);
        fputc(out_char, stdout);
        break;
      case 's':
        out_string = va_arg(argp, char *);
        print_string(out_string, MAX_DATA);
        break;
      default:
        sentinel("Invalid format");
      }
      check(!feof(stdin) && !ferror(stdin), "Input error.");
    } else {
      fputc(fmt[i], stdout);
    }
  }
  va_end(argp);
  return 0;
error:
  va_end(argp);
  return -1;
}

int main(int argc, char *argv[]) {
  char *first_name = NULL;
  char initial = ' ';
  char *last_name = NULL;
  int age = 0;

  print("What's your first name? ");
  int rc = read_scan("%s", MAX_DATA, &first_name);
  check(rc == 0, "Failed first name.");

  print("What's your initial? ");
  rc = read_scan("%c\n", &initial);
  check(rc == 0, "Failed initial.");

  print("What's your last name? ");
  rc = read_scan("%s", MAX_DATA, &last_name);
  check(rc == 0, "Failed last name.");

  print("How old are you? ");
  rc = read_scan("%d", &age);

  print("---- RESULTS ----\n");
  print("First Name: %s\n", first_name);
  print("Initial: '%c'\n", initial);
  print("Last Name: %s\n", last_name);
  print("Age: %d\n", age);

  free(first_name);
  free(last_name);
  return 0;
error:
  return -1;
}