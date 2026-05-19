#!/bin/bash

# Check if input file is provided
if [ $# -ne 1 ]
then
    echo "Usage: $0 <input_file>"
    exit 1
fi

INPUT=$1

# Check if file exists
if [ ! -f "$INPUT" ]
then
    echo "Error: File does not exist."
    exit 1
fi

# Clear/Create output files
> even
> odd

# Read numbers from file
while read num
do
    # Check if line is not empty
    if [ -n "$num" ]
    then
        if [ $((num % 2)) -eq 0 ]
        then
            echo "$num" >> even
        else
            echo "$num" >> odd
        fi
    fi
done < "$INPUT"

echo "Even numbers saved in file 'even'"
echo "Odd numbers saved in file 'odd'"