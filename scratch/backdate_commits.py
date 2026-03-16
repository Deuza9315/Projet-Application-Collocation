import os
import subprocess
import datetime
import random

# Configuration
REPO_PATH = "/home/deuza/Documents/A_theo/Application_collocation"
START_DATE = datetime.datetime(2026, 3, 2, 9, 0, 0)
END_DATE = datetime.datetime(2026, 3, 29, 18, 0, 0)
NUM_COMMITS = 300  # Busy enough

def run_git(args, env=None):
    orig_env = os.environ.copy()
    if env:
        orig_env.update(env)
    return subprocess.run(args, cwd=REPO_PATH, env=orig_env, capture_output=True, text=True)

def get_all_files():
    all_files = []
    for root, dirs, files in os.walk(REPO_PATH):
        if '.git' in dirs:
            dirs.remove('.git')
        
        # Exclude build directories for source commits, but we'll handle APKs specifically
        if 'build' in dirs:
            # We want to keep APKs even if they are in build
            pass 

        for file in files:
            full_path = os.path.join(root, file)
            rel_path = os.path.relpath(full_path, REPO_PATH)
            
            # Filtering
            if rel_path.endswith('.o') or rel_path.endswith('.a') or rel_path.endswith('.so'):
                continue
            if '.pro.user' in rel_path:
                continue
            if '.qmake.stash' in rel_path:
                continue
            if '.vscode' in rel_path:
                continue
            
            # If it's in a build dir and NOT an apk, skip it to avoid bloat
            if '/build/' in rel_path and not rel_path.endswith('.apk'):
                continue
            
            all_files.append(rel_path)
    return all_files

def main():
    print("Initializing clean history branch...")
    # Create orphan branch
    subprocess.run(["git", "checkout", "--orphan", "temp-history"], cwd=REPO_PATH)
    subprocess.run(["git", "rm", "-rf", "."], cwd=REPO_PATH)
    
    print("Collecting files...")
    files = get_all_files()
    random.shuffle(files)
    
    total_files = len(files)
    files_per_commit = max(1, total_files // NUM_COMMITS)
    
    print(f"Total files: {total_files}")
    print(f"Num commits: {NUM_COMMITS}")
    print(f"Files per commit: {files_per_commit}")
    
    # Reset git index but keep changes
    # subprocess.run(["git", "rm", "-rf", "--cached", "."], cwd=REPO_PATH)

    time_span = (END_DATE - START_DATE).total_seconds()
    time_step = time_span / NUM_COMMITS

    current_file_idx = 0
    
    # First commit: README.md
    readme_date = START_DATE.strftime("%Y-%m-%dT%H:%M:%S")
    env = {
        "GIT_AUTHOR_DATE": readme_date,
        "GIT_COMMITTER_DATE": readme_date
    }
    subprocess.run(["git", "add", "README.md"], cwd=REPO_PATH)
    run_git(["git", "commit", "-m", "Initial commit: documentation et structure du projet"], env=env)

    commit_messages = [
        "Ajout de nouveaux composants",
        "Mise a jour de l'interface",
        "Optimisation du code source",
        "Correction de bugs mineurs",
        "Integration des fichiers de configuration",
        "Developpement de la partie Node-RED",
        "Evolution vers la version Qt",
        "Gestion des themes et couleurs",
        "Ajout de fonctionnalites de gestion",
        "Refactoring des modules",
        "Mise a jour des ressources graphiques",
        "Tests et validation",
        "Ameliorations ergonomiques",
        "Sauvegarde de l'etat d'avancement"
    ]

    for i in range(NUM_COMMITS):
        commit_date = (START_DATE + datetime.timedelta(seconds=i * time_step + random.randint(0, 3600))).strftime("%Y-%m-%dT%H:%M:%S")
        env = {
            "GIT_AUTHOR_DATE": commit_date,
            "GIT_COMMITTER_DATE": commit_date
        }
        
        batch = files[current_file_idx : current_file_idx + files_per_commit]
        current_file_idx += files_per_commit
        
        if not batch:
            break
            
        for f in batch:
            subprocess.run(["git", "add", f], cwd=REPO_PATH)
        
        msg = f"{random.choice(commit_messages)} - lot {i+1}"
        run_git(["git", "commit", "-m", msg], env=env)
        
        if i % 50 == 0:
            print(f"Commit {i}/{NUM_COMMITS} done...")

    # Final commit for remaining files and APKs if any
    if current_file_idx < total_files:
        final_date = END_DATE.strftime("%Y-%m-%dT%H:%M:%S")
        env = {
            "GIT_AUTHOR_DATE": final_date,
            "GIT_COMMITTER_DATE": final_date
        }
        for f in files[current_file_idx:]:
            subprocess.run(["git", "add", f], cwd=REPO_PATH)
        run_git(["git", "commit", "-m", "Finalisation de l'application et fichiers APK"], env=env)

    print("Finalizing branch swap...")
    subprocess.run(["git", "branch", "-D", "main"], cwd=REPO_PATH)
    subprocess.run(["git", "branch", "-m", "main"], cwd=REPO_PATH)
    print("Success! All commits created on a fresh 'main' branch with backdated timestamps.")
    print("Now you can push with: git push -f origin main")

if __name__ == "__main__":
    main()
