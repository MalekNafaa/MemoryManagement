#!/bin/bash

# ============================================
# ✿ Process Memory Analysis Script ✿
# Usage: ./analyze.sh <PID>
# Collects memory usage info for a given process.
# ============================================

# Check if PID argument is passed
if [ -z "$1" ]; then
    echo "Error: Please provide a PID as an argument."
    echo "Usage: ./analyze.sh <PID>"
    exit 1
fi

PID=$1

# Check if process exists
if ! ps -p "$PID" > /dev/null; then
    echo "Error: Process with PID $PID does not exist."
    exit 1
fi

# Show process info (PID, VSZ, RSS, command)
echo "=== Process Memory Usage (PID: $PID) ==="
ps -p "$PID" -o pid,vsz,rss,comm

# Show memory mappings
echo -e "\n=== Memory Mappings (/proc/$PID/maps) ==="
cat "/proc/$PID/maps"
