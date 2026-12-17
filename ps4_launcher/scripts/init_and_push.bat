@echo off
REM Initialize git repo and push to GitHub to trigger automatic build
REM Run this from ps4_launcher directory

setlocal enabledelayedexpansion

echo =====================================
echo   GitHub Auto-Build Setup (Windows)
echo =====================================
echo.

REM Check if gh CLI is installed
where gh >nul 2>nul
if %errorlevel% neq 0 (
    echo Installing GitHub CLI...
    winget install --id GitHub.cli -e --accept-source-agreements --accept-package-agreements
    if errorlevel 1 (
        echo Please install GitHub CLI manually: https://cli.github.com/
        pause
        exit /b 1
    )
)

REM Check if already a git repo
if not exist ".git" (
    echo Initializing git repository...
    git init
    git add .
    git commit -m "Initial commit: PS4 HaxeFlixel Launcher"
) else (
    echo Git repository already exists
    git add .
    git commit -m "Update: PS4 HaxeFlixel Launcher" 2>nul || echo No changes to commit
)

REM Get repo name from user
echo.
set /p REPO_NAME=Enter GitHub repository name (e.g., user/ps4-hxf-launcher):

if "%REPO_NAME%"=="" (
    echo Error: Repository name required
    pause
    exit /b 1
)

REM Create repo on GitHub
echo Creating GitHub repository: %REPO_NAME%
gh repo create "%REPO_NAME%" --public --source=. --remote=origin --push

echo.
echo =====================================
echo   Done! Build triggered on GitHub
echo =====================================
echo.
echo Next steps:
echo 1. Go to: https://github.com/%REPO_NAME%/actions
echo 2. Watch the 'Build PS4 HaxeFlixel Launcher' workflow
echo 3. When complete, download 'hxf_launcher-pkg' artifact
echo 4. Or create a tag to trigger a release:
echo    git tag v1.0.0 && git push origin v1.0.0
echo.
echo The .pkg will be available in:
echo   - GitHub Actions artifacts (30 days)
echo   - GitHub Releases (permanent, on tag)
echo.
pause