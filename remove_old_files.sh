#!/bin/bash

# Check if two arguments are provided
if [ $# -ne 2 ]
then
    echo "Usage: $0 <folder_path> <number_of_days>"
    exit 1
fi

FOLDER=$1
DAYS=$2

# Check if folder exists
if [ ! -d "$FOLDER" ]
then
    echo "Error: Folder does not exist."
    exit 1
fi

# Remove files older than n days
find "$FOLDER" -type f -mtime +$DAYS -exec rm -f {} \;

echo "Files older than $DAYS days removed from $FOLDER"