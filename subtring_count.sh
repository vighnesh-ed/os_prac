#!/bin/bash

# Check if two arguments are provided
if [ $# -ne 2 ]
then
    echo "Usage: $0 <string> <substring>"
    exit 1
fi

STRING="$1"
SUBSTRING="$2"

count=0
temp="$STRING"

# Loop to find occurrences
while [[ "$temp" == *"$SUBSTRING"* ]]
do
    temp="${temp#*"$SUBSTRING"}"
    ((count++))
done

if [ $count -gt 0 ]
then
    echo "Substring '$SUBSTRING' found $count time(s) in the given string."
else
    echo "Substring '$SUBSTRING' not found in the given string."
fi