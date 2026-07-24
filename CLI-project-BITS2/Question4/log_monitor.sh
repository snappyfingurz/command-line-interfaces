#!/bin/bash

LOG_FILE="./application.log"
ERROR_REPORT="./error_report.txt"

generate_logs() {
    local messages=(
        "INFO: User login successful"
        "DEBUG: Cache hit for session 4421"
        "INFO: Page /dashboard loaded in 230ms"
        "ERROR: Database connection timeout after 30s"
        "WARNING: Memory usage at 85%"
        "INFO: File uploaded: report.pdf"
        "ERROR: Failed to send email - SMTP server unreachable"
        "DEBUG: Query executed in 45ms"
        "INFO: User logout"
        "ERROR: Disk space critically low on /dev/sda1"
        "WARNING: SSL certificate expires in 7 days"
        "INFO: Backup completed successfully"
        "ERROR: Permission denied accessing /etc/shadow"
        "DEBUG: Garbage collection freed 128MB"
        "INFO: New user registration"
    )

    echo "Starting log generation..."
    for msg in "${messages[@]}"; do
        timestamp=$(date '+%Y-%m-%d %H:%M:%S')
        echo "[$timestamp] $msg" >> "$LOG_FILE"
        sleep 1
    done
    echo "Log generation complete."
}

> "$LOG_FILE"

generate_logs &
LOG_PID=$!

echo "Monitoring $LOG_FILE for ERROR messages..."
echo "Error report will be saved to $ERROR_REPORT"
echo "==========================================="
echo ""

tail -f "$LOG_FILE" 2>/dev/null | grep --line-buffered "ERROR" | tee "$ERROR_REPORT" &
MONITOR_PID=$!

wait $LOG_PID

sleep 2

kill $MONITOR_PID 2>/dev/null

echo ""
echo "==========================================="
echo "Monitoring complete."
echo ""
echo "Full log:"
cat "$LOG_FILE"
echo ""
echo "Error report:"
cat "$ERROR_REPORT"
echo ""
echo "Total log entries: $(wc -l < "$LOG_FILE")"
echo "Total errors found: $(wc -l < "$ERROR_REPORT")"
