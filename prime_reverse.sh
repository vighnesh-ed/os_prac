#!/bin/bash

echo "Enter a number:"
read num

# ---------- PRIME CHECK ----------
if [ $num -le 1 ]
then
    echo "$num is NOT a prime number."
else
    flag=0
    for (( i=2; i<=num/2; i++ ))
    do
        if [ $((num % i)) -eq 0 ]
        then
            flag=1
            break
        fi
    done

    if [ $flag -eq 0 ]
    then
        echo "$num is a PRIME number."
    else
        echo "$num is NOT a prime number."
    fi
fi

# ---------- REVERSE NUMBER ----------
temp=$num
reverse=0

while [ $temp -gt 0 ]
do
    digit=$((temp % 10))
    reverse=$((reverse * 10 + digit))
    temp=$((temp / 10))
done

echo "Reverse of $num is: $reverse"