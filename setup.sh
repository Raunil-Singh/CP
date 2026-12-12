
#!/bin/bash

# Ensure we're inside the CP repository
CP_DIR="$(git rev-parse --show-toplevel 2>/dev/null)"

if [ -z "$CP_DIR" ]; then
    echo "Run this script from inside your CP git repository."
    exit 1
fi

mkdir -p "$CP_DIR/templates" "$CP_DIR/scripts" "$CP_DIR/contests"

# Base C++ template
cat > "$CP_DIR/templates/base.cpp" << 'EOF'
#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {

}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
EOF

# Contest creation
cat > "$CP_DIR/scripts/mk_contest" << 'EOF'
#!/bin/bash

mkdir -p "contests/$1"
echo "Created contests/$1"
EOF

# Create problem
cat > "$CP_DIR/scripts/mk" << 'EOF'
#!/bin/bash

CP_DIR="$(git -C "$(pwd)" rev-parse --show-toplevel 2>/dev/null)"

if [ -z "$CP_DIR" ]; then
    echo "Not inside CP repository"
    exit 1
fi

cp "$CP_DIR/templates/base.cpp" "$1.cpp"
echo "Created $1.cpp"
EOF

# Compile and run using input.txt/output.txt
cat > "$CP_DIR/scripts/run" << 'EOF'
#!/bin/bash

g++ -std=c++17 -O2 "$1.cpp" -o solution &&
./solution < input.txt > output.txt

echo "Output saved to output.txt"
EOF

# Compile and run interactively
cat > "$CP_DIR/scripts/dbg" << 'EOF'
#!/bin/bash

g++ -std=c++17 -g -O0 "$1.cpp" -o solution &&
./solution
EOF

# Make scripts executable
chmod +x "$CP_DIR/scripts/"*

# Add scripts to PATH
PATH_LINE="export PATH=\"$CP_DIR/scripts:\$PATH\""

if ! grep -Fq "$PATH_LINE" "$HOME/.bashrc"; then
    echo "$PATH_LINE" >> "$HOME/.bashrc"
fi

echo ""
echo "CP setup complete!"
echo "Repository: $CP_DIR"
echo "Scripts: $CP_DIR/scripts"
echo ""
echo "Run: source ~/.bashrc"
