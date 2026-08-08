#include "../src/dbg.h"
#include <dlfcn.h>
#include <stdlib.h>

const char *lib_file = "build/libex29.so";

typedef int (*lib_function)(const char *data, int len);

int test_print_a_message() {
  void *lib = dlopen(lib_file, RTLD_NOW);
  check(lib != NULL, "Failed to open the library %s: %s", lib_file, dlerror());

  lib_function func = dlsym(lib, "print_a_message");
  check(func != NULL, "Failed to find print_a_message in the library %s: %s",
        lib_file, dlerror());

  int rc = func("Hello, world!", 13);
  check(rc == 0, "Expected print_a_message to return 0, got %d", rc);

  rc = dlclose(lib);
  check(rc == 0, "Failed to close %s", lib_file);

  return 0;

error:
  return 1;
}

int test_uppercase() {
  void *lib = dlopen(lib_file, RTLD_NOW);
  check(lib != NULL, "Failed to open the library %s: %s", lib_file, dlerror());

  lib_function func = dlsym(lib, "uppercase");
  check(func != NULL, "Failed to find uppercase in the library %s: %s",
        lib_file, dlerror());

  int rc = func("hello, world!", 13);
  check(rc == 0, "Expected uppercase to return 0, got %d", rc);

  rc = dlclose(lib);
  check(rc == 0, "Failed to close %s", lib_file);

  return 0;

error:
  return 1;
}

int test_lowercase() {
  void *lib = dlopen(lib_file, RTLD_NOW);
  check(lib != NULL, "Failed to open the library %s: %s", lib_file, dlerror());

  lib_function func = dlsym(lib, "lowercase");
  check(func != NULL, "Failed to find lowercase in the library %s: %s",
        lib_file, dlerror());

  int rc = func("HELLO, WORLD!", 13);
  check(rc == 0, "Expected lowercase to return 0, got %d", rc);

  rc = dlclose(lib);
  check(rc == 0, "Failed to close %s", lib_file);

  return 0;

error:
  return 1;
}

int test_fail_on_purpose() {
  void *lib = dlopen(lib_file, RTLD_NOW);
  check(lib != NULL, "Failed to open the library %s: %s", lib_file, dlerror());

  lib_function func = dlsym(lib, "fail_on_purpose");
  check(func != NULL, "Failed to find fail_on_purpose in the library %s: %s",
        lib_file, dlerror());

  int rc = func("This should fail.", 18);
  check(rc != 0, "Expected fail_on_purpose to return non-zero");

  rc = dlclose(lib);
  check(rc == 0, "Failed to close %s", lib_file);

  return 0;

error:
  return 1;
}

int main() {
  int total_failures = 0;

  total_failures += test_print_a_message();
  total_failures += test_uppercase();
  total_failures += test_lowercase();
  total_failures += test_fail_on_purpose();

  if (total_failures > 0) {
    log_err("Failed %d tests", total_failures);
    return 1;
  }

  log_info("All tests passed.");
  return 0;
}
