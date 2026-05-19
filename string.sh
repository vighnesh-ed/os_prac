#!/bin/bash

#Write a shell script to check whether password is strong or weak

read -p "Enter username: " username
read -s -p "Enter password: " password
echo

if [ ${#username} -lt 5 ]; then
  echo "Username must be at least 5 characters long"
  exit 1
fi

if [ ${#password} -lt 8 ]; then
  echo "Password must be at least 8 characters long"
  exit 1
fi

if [[ ! $password =~ [0-9] ]]; then
  echo "Password must contain at least one number"
  exit 1
fi

if [[ ! $password =~ [@#$%^&*] ]]; then
  echo "Password must contain at least one speacial character"
  exit 1
fi

if [[ ! $password =~ [A-Z] ]]; then
  echo "Password must contain at least one capital letter"
  exit 1
fi

echo "Username and password are valid"
