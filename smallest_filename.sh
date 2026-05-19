#!/bin/bash

min_length=1000
smallest_file=""

# Loop through all files in current directory
for file in *
do
    # Check if it is a regular file
    if [ -f "$file" ]
    then
        length=${#file}

        if [ $length -lt $min_length ]
        then
            min_length=$length
            smallest_file="$file"
        fi
    fi
done

if [ -z "$smallest_file" ]
then
    echo "No files found in current directory."
else
    echo "Smallest file name: $smallest_file"
    echo "Length: $min_length"
fi