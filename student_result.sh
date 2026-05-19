#!/bin/bash

echo "Enter Student Name:"
read name

echo "Enter marks for Subject 1:"
read m1
echo "Enter marks for Subject 2:"
read m2
echo "Enter marks for Subject 3:"
read m3

# Calculate total
total=$((m1 + m2 + m3))

# Calculate percentage
percentage=$((total / 3))

echo "-------------------------"
echo "Student Name: $name"
echo "Total Marks: $total"
echo "Percentage: $percentage%"
echo "-------------------------"

# Check result
if [ $m1 -lt 35 ] || [ $m2 -lt 35 ] || [ $m3 -lt 35 ]
then
    echo "Result: FAIL"
else
    if [ $percentage -ge 60 ]
    then
        echo "Result: FIRST CLASS"
    elif [ $percentage -ge 50 ]
    then
        echo "Result: SECOND CLASS"
    elif [ $percentage -ge 35 ]
    then
        echo "Result: PASS CLASS"
    else
        echo "Result: FAIL"
    fi
fi