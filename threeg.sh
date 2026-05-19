#!/bin/bash

read -p "Enter first number " one
read -p "Enter second number " two
read -p "Enter third number " three
echo

if [[ $one -gt $two && $one -gt $three ]]; then
	echo "First number is the largest"

elif [[ $two -gt $one && $two -gt $three ]]; then
	echo "Second number is the largest"

elif [[ $three -gt $one && $two -gt $two ]]; then
	echo "Third number is the largest"

else
	echo "Two numbers are equal"
fi
