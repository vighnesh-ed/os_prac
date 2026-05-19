#!/bin/bash

# Check if directory argument is given
if [ $# -eq 0 ]
then
    echo "Usage: $0 <directory_to_backup>"
    exit 1
fi

SOURCE=$1
DATE=$(date +"%Y-%m-%d")
BACKUP_NAME="backup_$DATE.tar.gz"

# Create compressed backup
tar -czf $BACKUP_NAME $SOURCE

echo "Backup created successfully: $BACKUP_NAME"