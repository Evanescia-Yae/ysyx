#!/bin/bash

count=0
status=0
while true; do
  bash ./return_code.sh >return_code_stdout 2>return_code_stderr
  status=$?
  count=$((count + 1))
  if [[ status -ne 0 ]]; then
    break
  fi
done

echo "失败了$count次"
