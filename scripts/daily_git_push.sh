#!/bin/bash

set -e

# Resolve repository root from this script's location
REPO="$(git -C "$(dirname "$0")/.." rev-parse --show-toplevel)"

cd "$REPO"

# Latest commit timestamp
LAST_COMMIT=$(git log -1 --format=%ct)
NOW=$(date +%s)

# Require 24 hours between commits
if (( NOW - LAST_COMMIT < 86400 )); then
    echo "Less than 24 hours since last commit. Skipping."
    exit 0
fi

git add -A

if ! git diff --cached --quiet; then
    git commit -m "Automated backup: $(date '+%Y-%m-%d %H:%M:%S')"
    git push origin HEAD
else
    echo "No changes to commit."
fi
