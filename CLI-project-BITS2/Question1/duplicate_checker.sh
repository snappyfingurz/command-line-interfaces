#!/bin/bash

SUBMISSION_DIR="./submissions"
BACKUP_DIR="./unique_backup"
DUPLICATE_DIR="./duplicates"
REPORT_FILE="./report.txt"
ERROR_LOG="./errors.log"

mkdir -p "$BACKUP_DIR" 2>>"$ERROR_LOG"
mkdir -p "$DUPLICATE_DIR" 2>>"$ERROR_LOG"

total=0
dup_count=0
backed_up=0

declare -A seen_hashes

for file in "$SUBMISSION_DIR"/*; do
    if [ ! -f "$file" ]; then
        echo "Skipping non-file: $file" 2>>"$ERROR_LOG"
        continue
    fi

    total=$((total + 1))
    hash=$(md5sum "$file" 2>>"$ERROR_LOG" | awk '{print $1}')

    if [ -z "$hash" ]; then
        echo "Failed to hash: $file" >> "$ERROR_LOG"
        continue
    fi

    if [ -n "${seen_hashes[$hash]}" ]; then
        mv "$file" "$DUPLICATE_DIR/" 2>>"$ERROR_LOG"
        dup_count=$((dup_count + 1))
    else
        seen_hashes[$hash]="$file"
        cp "$file" "$BACKUP_DIR/" 2>>"$ERROR_LOG"
        backed_up=$((backed_up + 1))
    fi
done

echo "===== Submission Report =====" > "$REPORT_FILE"
echo "Total files processed: $total" >> "$REPORT_FILE"
echo "Duplicates found: $dup_count" >> "$REPORT_FILE"
echo "Unique files backed up: $backed_up" >> "$REPORT_FILE"
echo "=============================" >> "$REPORT_FILE"

cat "$REPORT_FILE"
