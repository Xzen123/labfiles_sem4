# auto_commit_service.py

import os
import subprocess
import time
from datetime import datetime
from watchdog.observers import Observer
from watchdog.events import FileSystemEventHandler
import sys

class AutoGitCommit(FileSystemEventHandler):
    def __init__(self, repo_path):
        self.repo_path = repo_path
        self.last_commit_time = 0
        self.debounce_seconds = 2  # Wait 2 seconds after last change
        self.pending_files = set()
        
    def should_ignore(self, path):
        ignore_patterns = [
            '.git/', '__pycache__/', '.pyc', 
            'auto_commit_service.py', '.log',
            'node_modules/', 'venv/', 'env/'
        ]
        return any(pattern in path for pattern in ignore_patterns)
    
    def on_modified(self, event):
        if event.is_directory or self.should_ignore(event.src_path):
            return
            
        self.pending_files.add(os.path.basename(event.src_path))
        self.last_commit_time = time.time()
        print(f"💾 Detected change: {os.path.basename(event.src_path)}")
    
    def on_created(self, event):
        self.on_modified(event)
    
    def commit_and_push(self):
        if not self.pending_files:
            return
            
        try:
            os.chdir(self.repo_path)
            
            # Check for actual changes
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
            files_str = ', '.join(list(self.pending_files)[:3])
            if len(self.pending_files) > 3:
                files_str += f' (+{len(self.pending_files)-3} more)'
            
            timestamp = datetime.now().strftime('%H:%M:%S')
            commit_msg = f"Auto: {files_str} [{timestamp}]"
            
            # Commit
            subprocess.run(
                ['git', 'commit', '-m', commit_msg],
                capture_output=True,
                check=True
            )
            
            # Push
            print(f"📤 Pushing to GitHub...", end=" ", flush=True)
            subprocess.run(
                ['git', 'push', 'origin', 'main'],
                capture_output=True,
                check=True
            )
            
            print(f"✅ Done!")
            self.pending_files.clear()
            
        except subprocess.CalledProcessError as e:
            print(f"❌ Error: {e}")

def main():
    # Get repo path
    if len(sys.argv) > 1:
        repo_path = sys.argv[1]
    else:
        repo_path = os.getcwd()
    
    print("=" * 60)
    print("🤖 AUTOMATIC GIT COMMIT & PUSH SERVICE")
    print("=" * 60)
    print(f"📁 Monitoring: {repo_path}")
    print(f"⚡ Auto-commit enabled!")
    print(f"🔄 Auto-push to GitHub enabled!")
    print("\n✨ Just save your files - everything else is automatic!")
    print("🛑 Press Ctrl+C to stop\n")
    print("-" * 60)
    
    event_handler = AutoGitCommit(repo_path)
    observer = Observer()
    observer.schedule(event_handler, repo_path, recursive=True)
    observer.start()
    
    try:
        while True:
            time.sleep(1)
            
            # Check if we should commit
            if event_handler.pending_files:
                time_since_last = time.time() - event_handler.last_commit_time
                if time_since_last >= event_handler.debounce_seconds:
                    event_handler.commit_and_push()
                    
    except KeyboardInterrupt:
        observer.stop()
        print("\n\n👋 Auto-commit service stopped")
    
    observer.join()

if __name__ == "__main__":
    main()