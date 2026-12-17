#!/bin/bash
# Initialize git repo and push to GitHub to trigger automatic build
# Run this from ps4_launcher directory

set -e

echo "====================================="
echo "  GitHub Auto-Build Setup"
echo "====================================="
echo ""

# Check if gh CLI is installed
if ! command -v gh &> /dev/null; then
    echo "Installing GitHub CLI..."
    curl -fsSL https://cli.github.com/packages/githubcli-archive-keyring.gpg | sudo dd of=/usr/share/keyrings/githubcli-archive-keyring.gpg
    echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/githubcli-archive-keyring.gpg] https://cli.github.com/packages stable main" | sudo tee /etc/apt/sources.list.d/github-cli.list > /dev/null
    sudo apt update && sudo apt install gh -y
fi

# Check if already a git repo
if [ ! -d ".git" ]; then
    echo "Initializing git repository..."
    git init
    git add .
    git commit -m "Initial commit: PS4 HaxeFlixel Launcher"
else
    echo "Git repository already exists"
    git add .
    git commit -m "Update: PS4 HaxeFlixel Launcher" 2>/dev/null || echo "No changes to commit"
fi

# Get repo name from user
echo ""
read -p "Enter GitHub repository name (e.g., user/ps4-hxf-launcher): " REPO_NAME

if [ -z "$REPO_NAME" ]; then
    echo "Error: Repository name required"
    exit 1
fi

# Create repo on GitHub
echo "Creating GitHub repository: $REPO_NAME"
gh repo create "$REPO_NAME" --public --source=. --remote=origin --push

echo ""
echo "====================================="
echo "  Done! Build triggered on GitHub"
echo "====================================="
echo ""
echo "Next steps:"
echo "1. Go to: https://github.com/$REPO_NAME/actions"
echo "2. Watch the 'Build PS4 HaxeFlixel Launcher' workflow"
echo "3. When complete, download 'hxf_launcher-pkg' artifact"
echo "4. Or create a tag to trigger a release:"
echo "   git tag v1.0.0 && git push origin v1.0.0"
echo ""
echo "The .pkg will be available in:"
echo "  - GitHub Actions artifacts (30 days)"
echo "  - GitHub Releases (permanent, on tag)"