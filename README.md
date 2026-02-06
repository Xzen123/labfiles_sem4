# Auto-Commit to GitHub 
> Automatically commit and push your files to GitHub on save. No more manual git commands!

##  Features

- Auto-commit & push on file save
- Smart 3-second delay to batch saves
- Automatic commit messages with timestamps
- Real-time terminal feedback

## Installation

```bash
pip install watchdog
```

##  Setup

```bash
# Navigate to your project folder
cd /path/to/your/project

# Initialize git
git init

# Add all files
git add .

# First commit
git commit -m "Initial commit"

# Connect to GitHub (replace with your repo!)
git remote add origin https://github.com/YOUR-USERNAME/YOUR-REPO-NAME.git

# Set branch and push
git branch -M main
git push -u origin main
```

##  Usage

1. Copy `autocommit.py` to your project folder
2. Run the script:
   ```bash
   python autocommit.py
   ```
3. Save your files - they auto-push to GitHub!
4. Stop with `Ctrl+C`

## ⚙️ Configuration

Edit these in `autocommit.py`:

```python
self.debounce_seconds = 3  # Delay before pushing
ignore = ['.git', '__pycache__', 'venv']  # Files to ignore
```

## 🔧 Troubleshooting

**Authentication issues?** Use SSH:
```bash
ssh-keygen -t ed25519 -C "your.email@example.com"
# Add public key to GitHub → Settings → SSH keys
git remote set-url origin git@github.com:YOUR-USERNAME/YOUR-REPO-NAME.git
```

##  Example

```
 AUTO-COMMIT & PUSH TO GITHUB
 Watching: /home/user/project
 Uploading to: github.com/user/repo.git

 File saved: script.py
Pushing to GitHub... Success!
```

## Note

This commits **every save**. Use `.gitignore` for sensitive files!

##  License

MIT - Use freely!

---

** Star if this saved you time!**

Created by [@Xzen123](https://github.com/Xzen123)
