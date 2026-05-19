#!/bin/bash

# Check if argument is provided
if [ $# -ne 1 ]
then
    echo "Usage: $0 <limit>"
    exit 1
fi

n=$1

# Function to calculate sum of n even numbers
sum_even() {
    limit=$1
    sum=0
    even=2

    for (( i=1; i<=limit; i++ ))
    do
        sum=$((sum + even))
        even=$((even + 2))
    done

    echo "Sum of first $limit even numbers is: $sum"
}

# Call function
sum_even $n