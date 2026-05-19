#!/bin/bash

echo "===== Smart Calculator ====="

echo "Enter first number: "
read a
echo "Enter second number: "
read b

echo "Choose operation:"
echo "1. Addition (+)"
echo "2. Subtraction (-)"
echo "3. Multiplication (*)"
echo "4. Division (/)"

echo "Enter choice (1-4): "
read choice

case $choice in
  1)
    result=$((a + b))
    echo "Result: $a + $b = $result"
    ;;
  2)
    result=$((a - b))
    echo "Result: $a - $b = $result"
    ;;
  3)
    result=$((a * b))
    echo "Result: $a * $b = $result"
    ;;
  4)
    if [ $b -eq 0 ]; then
      echo "Error: Division by zero is not allowed"
    else
      result=$((a / b))
      echo "Result: $a / $b = $result"
    fi
    ;;
  *)
    echo "Invalid choice"
    ;;
esac
