# Auto-Commit to GitHub using Python 🚀

> **Tired of manually committing and pushing files?** This Python script automatically commits and pushes your changes to GitHub whenever you save a file!

## 📖 About

This project was created out of frustration with the repetitive task of manually saving, committing, and pushing files to GitHub. Now, just save your file and let the script handle the rest!

## ✨ Features

- 🔄 **Automatic commit & push** on file save
- ⏱️ **Smart delay** to batch multiple saves
- 📝 **Descriptive commit messages** with timestamps
- 🎯 **Ignores** git files, cache, and other unnecessary files
- 💬 **Real-time feedback** in terminal

## 📋 Prerequisites

- Python 3.6+
- Git installed
- GitHub account
- pip (Python package manager)

## 🚀 Quick Start

### Step 1: Install Dependencies

```bash
pip install watchdog
```

### Step 2: Download the Script

Copy the `autocommit.py` file to your project folder, or clone this repository:

```bash
git clone https://github.com/YOUR-USERNAME/autocommit.git
cd autocommit
```

### Step 3: Initial Git Setup

Navigate to your project folder and run these commands:

```bash
# Navigate to your project folder
cd /path/to/your/project/folder

# Initialize git repository
git init

# Add all your files
git add .

# Create first commit
git commit -m "Initial commit"

# Connect to your GitHub repository (replace with your details!)
git remote add origin https://github.com/YOUR-USERNAME/YOUR-REPO-NAME.git

# Set main branch
git branch -M main

# Push to GitHub
git push -u origin main
```

### Step 4: Run the Auto-Commit Script

```bash
python autocommit.py
```

That's it! Now every time you save a file, it will automatically commit and push to GitHub! 🎉

## 📖 How to Use

1. **Start the script** in your project directory:
   ```bash
   python autocommit.py
   ```

2. **Work on your files** as normal in your favorite editor (VS Code, PyCharm, etc.)

3. **Save your files** (`Ctrl+S` or `Cmd+S`)

4. **Watch the magic happen!** The script will automatically:
   - Detect the file change
   - Wait 3 seconds (to batch multiple saves)
   - Commit with a descriptive message
   - Push to GitHub

5. **Stop the script** when done with `Ctrl+C`

## ⚙️ Configuration

You can customize the script behavior by editing these variables in `autocommit.py`:

```python
# Time to wait after file save before committing (in seconds)
self.debounce_seconds = 3

# Files and folders to ignore
ignore = ['.git', '__pycache__', '.pyc', 'autocommit.py', 
          '.log', 'node_modules', 'venv', 'env']

# Branch name (change if you use a different default branch)
git push origin main  # Change 'main' to your branch name
```

## 📁 Project Structure

```
your-project/
├── autocommit.py          # The auto-commit script
├── your-files.py          # Your project files
├── .git/                  # Git repository (auto-created)
└── README.md              # This file
```

## 🔧 Troubleshooting

### "Not a git repository" error
Make sure you've initialized git in your folder:
```bash
git init
```

### "No remote repository" error
Connect your folder to GitHub:
```bash
git remote add origin https://github.com/YOUR-USERNAME/YOUR-REPO-NAME.git
```

### Authentication issues
Use SSH keys for passwordless authentication:
```bash
# Generate SSH key
ssh-keygen -t ed25519 -C "your.email@example.com"

# Add to GitHub: Settings → SSH and GPG keys → New SSH key

# Change remote to SSH
git remote set-url origin git@github.com:YOUR-USERNAME/YOUR-REPO-NAME.git
```

### Script not detecting changes
- Make sure you're saving the file (`Ctrl+S`)
- Check if the file is in the ignore list
- Verify watchdog is installed: `pip install watchdog`

## 🛡️ What Gets Ignored?

The script automatically ignores:
- `.git/` - Git internal files
- `__pycache__/` - Python cache
- `*.pyc` - Compiled Python files
- `autocommit.py` - The script itself
- `node_modules/` - Node.js dependencies
- `venv/`, `env/` - Virtual environments
- `.log` files
- `.DS_Store` - macOS system files

## 💡 Tips

- **Run in background**: Use `nohup python autocommit.py &` (Linux/Mac) to run in background
- **VS Code**: Open a terminal in VS Code and run the script there
- **Multiple projects**: Copy `autocommit.py` to each project folder
- **Customize commit messages**: Edit the `commit_msg` variable in the script

## 📝 Example Output

```
======================================================================
🤖 AUTO-COMMIT & PUSH TO GITHUB
======================================================================
📁 Watching: /home/user/my-project
📤 Uploading to: https://github.com/username/my-project.git
⚡ Auto-commit: ON
⏱️  Delay: 3 seconds after save

✨ Just save your files - they'll automatically upload to GitHub!
🛑 Press Ctrl+C to stop

----------------------------------------------------------------------
💾 File saved: script.py
📤 Pushing to GitHub... ✅ Success!
💾 File saved: README.md
📤 Pushing to GitHub... ✅ Success!
```

## 🤝 Contributing

Feel free to fork this project and customize it for your needs! If you have improvements, submit a pull request.

## ⚠️ Warning

This script commits **every save**. Be mindful of:
- Sensitive data (use `.gitignore`)
- Large files
- Frequent saves (creates many commits)

## 📄 License

MIT License - feel free to use and modify!

## 🙏 Acknowledgments

Created out of pure laziness and frustration with manual git operations. You're welcome! 😄

---

## 🔗 Links

- [GitHub Repository](https://github.com/YOUR-USERNAME/YOUR-REPO-NAME)
- [Report Issues](https://github.com/YOUR-USERNAME/YOUR-REPO-NAME/issues)

---

**⭐ If this saved you time, give it a star!**

---

### 📧 Contact

Created by [@YOUR-USERNAME](https://github.com/YOUR-USERNAME)

---

## 🎯 One-Line Setup

```bash
git init && git add . && git commit -m "Initial commit" && git remote add origin https://github.com/YOUR-USERNAME/YOUR-REPO-NAME.git && git branch -M main && git push -u origin main && pip install watchdog && python autocommit.py
```

---

**Happy coding! 🚀** Never manually commit again!
