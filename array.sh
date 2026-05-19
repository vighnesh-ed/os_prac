#!/bin/bash

marks=()

echo "Enter marks for 5 subjects"

for i in {1..5}
do
  read -p "Subject $i: " mark
  marks+=("$mark")
done

sum=0
max=${marks[0]}
min=${marks[0]}

for m in "${marks[@]}"
do
  sum=$((sum + m))

  if [ "$m" -gt "$max" ]; then
    max=$m
  fi

  if [ "$m" -lt "$min" ]; then
    min=$m
  fi
done

average=$((sum / ${#marks[@]}))

echo "Highest mark : $max"
echo "Lowest mark  : $min"
echo "Average      : $average"
