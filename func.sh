#!/bin/bash

calculate_total() {
  total=$((m1 + m2 + m3))
}

calculate_average() {
  average=$((total / 3))
}

check_result() {
  if [ "$average" -ge 40 ]; then
    result="PASS"
  else
    result="FAIL"
  fi
}

read -p "Enter marks for subject 1: " m1
read -p "Enter marks for subject 2: " m2
read -p "Enter marks for subject 3: " m3

calculate_total
calculate_average
check_result

echo "Total Marks   : $total"
echo "Average Marks : $average"
echo "Result        : $result"
