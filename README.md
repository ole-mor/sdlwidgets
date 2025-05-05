
## How to use.

- Get SDL3 sourcefiles and put it in vendored/SDL* (currently using version 3.2.10)
- Add a /build directory, and do cmake .. to build from CMakeLists.txt
- Run nodemon in terminal during development, or use executable in /build/debug/.

## Core Components

### Application Context
The `AppContext` struct (in `application.h`) manages:
- Window and renderer
- Performance timing
- Mouse input state
- Layout tree
- Current page

### Layout System
Provides a tree-based layout management system for organizing UI elements.

### Page Management
Pages encapsulate content and handle:
- Event processing
- Content updates
- Rendering
- Animation

## Development Workflow (Git)

This project uses Git for version control. Here's a basic workflow for managing features or development versions:

1.  **Start a New Feature/Version:**
    *   Ensure your `main` branch is up-to-date:
        ```bash
        git checkout main
        git pull origin main
        ```
    *   Create a new branch for your work (e.g., `feature/new-widget` or `dev/v0.2`):
        ```bash
        git checkout -b feature/new-widget
        ```

2.  **Work on the Feature Branch:**
    *   Make your code changes.
    *   Commit your changes frequently:
        ```bash
        git add .
        git commit -m "Implement basic button widget"
        ```
    *   Push your branch to the remote repository to back it up and potentially collaborate:
        ```bash
        git push -u origin feature/new-widget
        ```
        *(The `-u` flag sets the upstream branch, so future `git push` commands from this branch will automatically go to `origin/feature/new-widget`)*

3.  **Update Main Branch with Completed Feature:**
    *   Once the feature is complete and tested, switch back to the `main` branch:
        ```bash
        git checkout main
        ```
    *   Ensure `main` is still up-to-date:
        ```bash
        git pull origin main
        ```
    *   Merge your feature branch into `main`:
        ```bash
        git merge --no-ff feature/new-widget
        ```
        *(Using `--no-ff` creates a merge commit, preserving the history of the feature branch)*
    *   Resolve any merge conflicts if they occur.
    *   Push the updated `main` branch:
        ```bash
        git push origin main
        ```
        *(Your `feature/new-widget` branch still exists locally and remotely at this point)*

4.  **Clean Up:**
    *   If you no longer need the feature branch, you can delete it locally:
        ```bash
        git branch -d feature/new-widget
        ```
        *(Use `-D` instead of `-d` if the branch hasn't been fully merged and you still want to delete it)*
    *   You can also delete it from the remote repository:
        ```bash
        git push origin --delete feature/new-widget
        ```

5.  **Moving between branches:**
git add README.md
git commit -m "Update README with development workflow"
# Now you can switch branches
git checkout main

or 

* This saves the current branch 
git stash push -m "README workflow edits"
# Now you can switch branches
git checkout main

* When back in the branch do: to load the saved state
git checkout feature/new-widget
git stash pop


## Possible future stuff

- We can do like an embedded integration using zephyr.
https://github.com/zephyrproject-rtos/zephyr

- We can connect it to llm and mcp based systems?
- Microservices bridge.


After cloning the repo, which now enables us to get sdl and sdl_ttf libraries, we need to install sdl_ttf's dependencies. 

We do this by using either the bash script download.sh, or Get-GitModules.ps1 inside of /vendored/SDL_ttf/external

If issues arise, try to iterate, because this is required for the application to run. 

Then do 

"""
cd build && cmake .. | 
"""

Followed by running nodemon in the project root.  



Ole Mathias Ornæs (ole.ornas@gmail.com)

