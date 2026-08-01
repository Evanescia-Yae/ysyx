#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define print(x) printf(#x ": %zu\n", sizeof(x))

int main() {
  print(int);
  print(unsigned);
  print(long long);
  print(long);
  print(short);
  print(char);
  print(unsigned char);
  print(uint_least8_t);
  print(int_least16_t);
  print(int_least32_t);
  print(int_least64_t);
  print(uint_least32_t);
  print(uint_fast8_t);
  print(uint_fast16_t);
  print(ptrdiff_t);
  print(intptr_t);
  printf("INT_FAST16_MAX: %ld\n", INT_FAST16_MAX);
  printf("UINT_FAST16_MAX: %lu\n", UINT_FAST16_MAX);
  printf("INT_LEAST16_MIN: %ld\n", INT_LEAST16_MIN);
  printf("UINT_LEAST16_MAX: %lu\n", UINT_LEAST16_MAX);
  printf("PTRDIFF_MAX: %ld\n", PTRDIFF_MAX);
}