#!/bin/sh

echo "Enter the first number"
read num1
echo "Enter the second number"
read num2

echo `expr num1 + num2`

sum=$((num1 + num2))
echo "sum is $sum"

diff=$((num1 - num2))
echo "difference is $diff"

mul=$((num1 * num2))
echo "multiplication is $mul"

div=$((num1 / num2))
echo "division is $div"