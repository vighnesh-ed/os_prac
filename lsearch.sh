#!/bin/bash

arr=(apple banana mango)

read -p "Enter key " key
echo

found=0

for item in "${arr[@]}"; do
	if [[ $item == $key ]]; then
		found=1
		break
	fi
done


if [[ $found -eq 1 ]]; then
	echo "Found"
else
	echo "Not found"
fi