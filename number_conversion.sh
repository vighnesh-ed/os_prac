#!/bin/bash

echo "Choose conversion:"
echo "1. Decimal to Binary"
echo "2. Binary to Decimal"
read choice

case $choice in

1)
    echo "Enter Decimal number:"
    read dec

    if [ $dec -eq 0 ]
    then
        echo "Binary: 0"
        exit
    fi

    bin=""
    while [ $dec -gt 0 ]
    do
        rem=$((dec % 2))
        bin=$rem$bin
        dec=$((dec / 2))
    done

    echo "Binary: $bin"
    ;;

2)
    echo "Enter Binary number:"
    read bin

    dec=0
    power=0

    len=${#bin}

    for (( i=len-1; i>=0; i-- ))
    do
        digit=${bin:$i:1}
        dec=$((dec + digit * (2 ** power)))
        power=$((power + 1))
    done

    echo "Decimal: $dec"
    ;;

*)
    echo "Invalid choice"
    ;;

esac