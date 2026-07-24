#!/bin/bash

CONFIG_FILE="important_config.yaml"
BACKUP_DIR="$HOME/.vim/backup"
UNDO_DIR="$HOME/.vim/undodir"

mkdir -p "$BACKUP_DIR"
mkdir -p "$UNDO_DIR"

cat > "$CONFIG_FILE" << 'EOF'
database:
  host: localhost
  port: 5432
  name: production_db
  user: admin
  password: securepass123

server:
  port: 8080
  workers: 4
  timeout: 30

logging:
  level: INFO
  file: /var/log/app.log
EOF

echo "Created sample config file: $CONFIG_FILE"
echo ""
echo "To test recovery:"
echo "1. Open the file:  vi $CONFIG_FILE"
echo "2. Make some edits (don't save)"
echo "3. Simulate crash:  kill -9 \$(pgrep -f 'vi $CONFIG_FILE')"
echo "4. Recover:  vi -r $CONFIG_FILE"
echo ""
echo "To list recoverable files:  vi -r"
echo "To check for swap files:  ls -la .*.swp"
