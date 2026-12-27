# Fourth Calamity — Global Project Rules

- **Engine baseline:** Unreal Engine 5.5 (locked; never upgrade silently).
- **Platform:** Windows PC first, consoles later.
- **Visual direction:** Realistic AAA science fiction.
- **Source of truth:** Inspect the existing repo before editing. Never recreate, delete, or overwrite working systems without explicit approval.
- **Incremental workflow:** One task at a time from `Documentation/PHASE1_CHECKLIST.md`. Preserve a working build after every merge.
- **Branching & isolation:** Work on task branches/worktrees off `develop`. Do not edit the same UE assets/files across parallel agents.
- **Approval required before:** deleting project files, changing engine versions, adding major third-party dependencies, altering production DB data, deploying public servers, spending cloud budget, or publishing builds.
- **Honesty & completion rule:** Every task report must list plan, files changed, dependencies, compilation result, tests run, known issues, and remaining work. Never claim a task compiled or passed tests if it was not actually executed.
