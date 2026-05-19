#!/bin/bash

if [ $# -lt 2 ]; then
  echo "Usage: $0 <Name> <Mark1> <Mark2> ..."
  exit 1
fi

name=$1
shift   

total=0
count=0

for mark in "$@"
do
  if [ $mark -lt 0 ] || [ $mark -gt 100 ]; then
    echo "Invalid mark detected: $mark"
    exit 1
  fi

  total=$((total + mark))
  count=$((count + 1))
done

average=$((total / count))

echo "----- Student Report -----"
echo "Name     : $name"
echo "Subjects : $count"
echo "Total    : $total"
echo "Average  : $average"

if [ $average -ge 90 ]; then
  echo "Grade    : A"
elif [ $average -ge 75 ]; then
  echo "Grade    : B"
elif [ $average -ge 60 ]; then
  echo "Grade    : C"
else
  echo "Grade    : Fail"
fi
