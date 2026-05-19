#!/bin/bash

CORRECT_PIN=4321
MAX_ATTEMPTS=3
attempts=0

echo "===== Secure Login System ====="

while [ $attempts -lt $MAX_ATTEMPTS ]
do
  read -s -p "Enter PIN: " pin
  echo

  if [ "$pin" -eq "$CORRECT_PIN" ]; then
    echo "Access granted"
    exit 0
  else
    attempts=$((attempts + 1))
    remaining=$((MAX_ATTEMPTS - attempts))
    echo "Incorrect PIN. Attempts left: $remaining"
  fi
done

echo "Account locked due to multiple failed attempts"
