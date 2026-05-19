#!/bin/bash

CORRECT_PIN=1234
ACCOUNT_BALANCE=20000
ATM_CASH=50000

echo "===== Welcome to Secure ATM ====="

read -s -p "Enter your PIN: " pin
echo

if [ "$pin" -eq "$CORRECT_PIN" ]; then
  echo "PIN verified successfully"

  read -p "Enter withdrawal amount: " amount

  if [ $amount -le 0 ]; then
    echo "Invalid amount"
  
  elif [ $amount -gt $ACCOUNT_BALANCE ]; then
    echo "Insufficient account balance"

  elif [ $((amount % 500)) -ne 0 ]; then
    echo "Amount must be a multiple of 500"

  elif [ $amount -gt $ATM_CASH ]; then
    echo "ATM has insufficient cash"

  else
    ACCOUNT_BALANCE=$((ACCOUNT_BALANCE - amount))
    ATM_CASH=$((ATM_CASH - amount))

    echo "Please collect your cash: ₹$amount"
    echo "Remaining account balance: ₹$ACCOUNT_BALANCE"
  fi

else
  echo "Incorrect PIN. Access denied."
fi
