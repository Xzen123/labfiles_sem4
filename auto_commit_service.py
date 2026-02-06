import os
import subprocess
import time
from datetime import datetime
from watchdog.observers import Observer
from watchdog.events import FileSystemEventHandler

class AutoGitCommit(FileSystemEventHandler):
    def __init__(self, repo_path):
        self.repo_path = repo_path
        self.last_commit_time = 0
        self.debounce_seconds = 3
        self.pending_files = set()
        
    def should_ignore(self, path):
        ignore = ['.git', '__pycache__', '.pyc', 'auto_commit.py', 
                  '.log', 'node_modules', 'venv', 'env']
        return any(ig in path for ig in ignore)
    
    def on_modified(self, event):
        if event.is_directory or self.should_ignore(event.src_path):
            return
            
        filename = os.path.basename(event.src_path)
        self.pending_files.add(filename)
        self.last_commit_time = time.time()
        print(f"💾 File saved: {filename}")
    
    def on_created(self, event):
        self.on_modified(event)
    
    def commit_and_push(self):
        if not self.pending_files:
            return
            
        try:
            os.chdir(self.repo_path)
            
            # Check for changes
            status = subprocess.run(
                ['git', 'status', '--porcelain'],
                capture_output=True,
                text=True
            )
            
            if not status.stdout.strip():
                self.pending_files.clear()
                return
            
            # Git add
            subprocess.run(['git', 'add', '.'], check=True)
            
            # Create commit message
            files = ', '.join(list(self.pending_files)[:3])
            if len(self.pending_files) > 3:
                files += f' (+{len(self.pending_files)-3} more)'
            
            timestamp = datetime.now().strftime('%H:%M:%S')
            commit_msg = f"Auto-save: {files} [{timestamp}]"
            
            # Commit
            subprocess.run(['git', 'commit', '-m', commit_msg], 
                         capture_output=True, check=True)
            
            # Push
            print(f"📤 Pushing to GitHub...", end=" ", flush=True)
            result = subprocess.run(['git', 'push', 'origin', 'main'],
                                  capture_output=True, text=True)
            
            if result.returncode == 0:
                print("✅ Success!")
            else:
                print(f"❌ Failed: {result.stderr}")
            
            self.pending_files.clear()
            
        except subprocess.CalledProcessError as e:
            print(f"❌ Git error: {e}")
        except Exception as e:
            print(f"❌ Error: {e}")

def check_git_setup(repo_path):
    """Check if git is properly setup"""
    try:
        os.chdir(repo_path)
        
        # Check if git repo exists
        subprocess.run(['git', 'status'], 
                      capture_output=True, check=True)
        
        # Check if remote exists
        result = subprocess.run(['git', 'remote', '-v'],
                              capture_output=True, text=True, check=True)
        
        if not result.stdout:
            print("❌ No remote repository configured!")
            print("Run: git remote add origin https://github.com/USERNAME/REPO.git")
            return False
            
        return True
        
    except subprocess.CalledProcessError:
        print("❌ Not a git repository!")
        print("Run: git init")
        return False

def main():
    repo_path = os.getcwd()
    
    # Check git setup
    if not check_git_setup(repo_path):
        return
    
    # Get repo info
    result = subprocess.run(['git', 'config', '--get', 'remote.origin.url'],
                          capture_output=True, text=True, cwd=repo_path)
    repo_url = result.stdout.strip()
    
    print("=" * 70)
    print("🤖 AUTO-COMMIT & PUSH TO GITHUB")
    print("=" * 70)
    print(f"📁 Watching: {repo_path}")
    print(f"📤 Uploading to: {repo_url}")
    print(f"⚡ Auto-commit: ON")
    print(f"⏱️  Delay: 3 seconds after save")
    print("\n✨ Just save your files - they'll automatically upload to GitHub!")
    print("🛑 Press Ctrl+C to stop\n")
    print("-" * 70)
    
    event_handler = AutoGitCommit(repo_path)
    observer = Observer()
    observer.schedule(event_handler, repo_path, recursive=True)
    observer.start()
    
    try:
        while True:
            time.sleep(1)
            
            if event_handler.pending_files:
                elapsed = time.time() - event_handler.last_commit_time
                if elapsed >= event_handler.debounce_seconds:
                    event_handler.commit_and_push()
                    
    except KeyboardInterrupt:
        observer.stop()
        print("\n\n👋 Auto-commit stopped. Goodbye!")
    
    observer.join()

if __name__ == "__main__":
    main()