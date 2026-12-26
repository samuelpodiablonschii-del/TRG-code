# TRG Studio Workspace Mode and Git

Workspace Mode is enabled from **Editor Settings → Workspace Mode**. When enabled, the editor action bar includes a Git shortcut.

## Project management
- Projects are stored privately in the Studio app's files directory under `projects/`.
- Use **PROJECT** to create a project, switch the active project, create folders, open source files, and import source.
- The active project is remembered between launches.
- Cloned repositories are added as projects and selected automatically.

## Local Git
The Git Workspace panel uses JGit inside the Android app; it does not depend on Termux or an external Git executable.
- Initialize a repository in the active project.
- View branch and working-tree status.
- Stage all changes and create a commit.
- View recent commit history.
- Create branches and switch between local branches.

## GitHub remotes
- Set the `origin` HTTPS remote URL.
- Clone public repositories without credentials.
- Clone private repositories by entering a GitHub token in the clone dialog.
- Pull and push use a GitHub token entered for that operation.
- Tokens are not written to project files or saved in Studio preferences.

For a token, grant only the repository permissions needed for the intended operation. Do not paste a token into source code or commit it.

## Current limitations
- GitHub authentication is HTTPS token-based. Browser OAuth sign-in is not enabled because it requires a registered OAuth application and its client/redirect configuration.
- Branch operations currently cover local branch creation and switching; remote branch management and merge-conflict resolution are not exposed as dedicated screens.
- Git operations apply to the currently selected project.
- This feature has been committed to the repository but still requires an Android build and device test before it can be considered verified.
