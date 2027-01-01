# Team guide (Git workflow)

Rule: **everyone edits only their own files** (see the table in README.md). Then there are no merge conflicts.
If you must change `common.h`, tell the group first.

## One-time setup (each member)
```
git clone https://github.com/<leader-username>/hospital-os-simulator.git
cd hospital-os-simulator
git config user.name  "Your Name"
git config user.email "your-github-email"
```

## Daily work (each member)
```
git checkout main
git pull                              # get the latest code
git checkout -b <name>-<part>         # e.g. zaheer-banker   (first time only)
# ... edit ONLY your files, then check that everything still builds:
g++ -std=c++17 -Wall -Wextra -o hospital src/*.cpp
git add src/<your-files>
git commit -m "Short message about what you did"
git push -u origin <name>-<part>
```
Then on GitHub: **Compare & pull request** -> **Create pull request**. The leader reviews and presses **Merge pull request**.
After a merge, everyone runs `git checkout main && git pull` before starting new work.

## Leader's first upload
Copy this whole folder into the cloned repo folder, then:
```
git add .
git commit -m "Initial modular version"
git push
```

## Before the viva
Each member must be able to explain their own module line by line and run the program live.
