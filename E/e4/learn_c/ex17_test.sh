#!/bin/bash
set -e

# Clean up previous test database
rm -f dbfile
rm -f dbfile3

build/ex17 dbfile c 50 50
build/ex17 dbfile3 c 10 5  # max_data=10

assert_equal() {
  local expected="$1"
  local actual="$2"
  local msg="${3:-Assertion failed}"

  if [ "$actual" != "$expected" ]; then
    echo -e "[Error] $msg" >&2
    echo -e "  Expected: \"$expected\"" >&2
    echo -e "  Actual:   \"$actual\"" >&2
    exit 1
  fi
}

run_test() {
  local test_name="$1"
  shift
  echo "Running: $test_name"
  "$@"
  echo "  PASSED"
}

test_set() {
  # Test setting a record
  build/ex17 dbfile s 1 "Alice" "alice@example.com"
  output=$(build/ex17 dbfile g 1)
  assert_equal "1 Alice alice@example.com" "$output" "Set and get record"
}

test_get_unset() {
  # Test getting an unset record should fail
  if build/ex17 dbfile g 2 2>/dev/null; then
    echo "[Error] Getting unset record should fail" >&2
    exit 1
  fi
}

test_overwrite_set() {
  # Test setting an already set record should fail
  if build/ex17 dbfile s 1 "Bob" "bob@example.com" 2>/dev/null; then
    echo "[Error] Overwriting set record should fail" >&2
    exit 1
  fi
}

test_delete() {
  # Test deleting a record
  build/ex17 dbfile s 2 "Charlie" "charlie@example.com"
  build/ex17 dbfile d 2
  if build/ex17 dbfile g 2 2>/dev/null; then
    echo "[Error] Deleted record should not be gettable" >&2
    exit 1
  fi
}

test_list() {
  # Test listing records
  build/ex17 dbfile s 3 "David" "david@example.com"
  build/ex17 dbfile s 4 "Eve" "eve@example.com"
  output=$(build/ex17 dbfile l)
  # Should contain David and Eve (order may vary)
  echo "$output" | grep -q "3 David david@example.com"
  echo "$output" | grep -q "4 Eve eve@example.com"
}

test_find() {
  # Test finding by name
  build/ex17 dbfile s 5 "Frank" "frank@example.com"
  output=$(build/ex17 dbfile f "Frank")
  assert_equal "5 Frank frank@example.com" "$output" "Find by name"
}

test_find_not_found() {
  # Test finding non-existent name
  if build/ex17 dbfile f "NonExistent" 2>/dev/null; then
    echo "[Error] Finding non-existent name should fail" >&2
    exit 1
  fi
}

test_out_of_bounds() {
  # Test id out of bounds
  if build/ex17 dbfile g 100 2>/dev/null; then
    echo "[Error] ID out of bounds should fail" >&2
    exit 1
  fi
  if build/ex17 dbfile s 100 "Test" "test@example.com" 2>/dev/null; then
    echo "[Error] Setting ID out of bounds should fail" >&2
    exit 1
  fi
}

test_persistence() {
  # Test that data persists after close/reopen
  build/ex17 dbfile s 10 "Grace" "grace@example.com"
  build/ex17 dbfile s 11 "Heidi" "heidi@example.com"
  # Reopen and verify
  output=$(build/ex17 dbfile g 10)
  assert_equal "10 Grace grace@example.com" "$output" "Persistence after reopen - record 10"
  output=$(build/ex17 dbfile g 11)
  assert_equal "11 Heidi heidi@example.com" "$output" "Persistence after reopen - record 11"
}

test_dynamic_size() {
  # Test creating database with custom sizes
  rm -f dbfile2
  build/ex17 dbfile2 c 100 10
  build/ex17 dbfile2 s 0 "Test" "test@example.com"
  output=$(build/ex17 dbfile2 g 0)
  assert_equal "0 Test test@example.com" "$output" "Dynamic size database"
  rm -f dbfile2
}

test_email_and_name_truncation() {
  # Test that long names/emails are truncated
  long_name="ThisNameIsWayTooLong"
  long_email="ThisEmailIsAlsoWayTooLong@example.com"
  build/ex17 dbfile3 s 0 "$long_name" "$long_email"
  output=$(build/ex17 dbfile3 g 0)
  # Name should be truncated to 9 chars + null terminator
  expected_name="ThisNameI"
  expected_email="ThisEmail"
  assert_equal "0 $expected_name $expected_email" "$output" "Truncation test"
}

test_delete_then_reuse() {
  # Test that deleted slot can be reused
  build/ex17 dbfile s 20 "Original" "original@example.com"
  build/ex17 dbfile d 20
  build/ex17 dbfile s 20 "Reused" "reused@example.com"
  output=$(build/ex17 dbfile g 20)
  assert_equal "20 Reused reused@example.com" "$output" "Delete then reuse slot"
}

# Run all tests
run_test "test_set" test_set
run_test "test_get_unset" test_get_unset
run_test "test_overwrite_set" test_overwrite_set
run_test "test_delete" test_delete
run_test "test_list" test_list
run_test "test_find" test_find
run_test "test_find_not_found" test_find_not_found
run_test "test_out_of_bounds" test_out_of_bounds
run_test "test_persistence" test_persistence
run_test "test_dynamic_size" test_dynamic_size
run_test "test_email_and_name_truncation" test_email_and_name_truncation
run_test "test_delete_then_reuse" test_delete_then_reuse

echo ""
echo "All tests passed!"