# Build Log

## 2026-12-15 — Initial repo and environment setup

**Goal:** Set up the development environment and project structure.

**What I did:**
- Created the GitHub repo and cloned it locally
- Set up PlatformIO in VS Code (C++ / Arduino framework)
- Created the folder structure: separate source folders for the alarm unit,
  remote unit, and tools, with one PlatformIO environment for each

**Decisions:**
- Chose C++ with PlatformIO over MicroPython because I wanted to practice embedded programming and a compiled language. 
- - Haven't used C++ in awhile and want a refresher
- Moved the repo out of OneDrive because syncing can lock files that Git and PlatformIO need to write to

**Problems and fixes:**
- Accidentally cloned into a nested folder; moved the inner repo out
  and verified with `git status`

**Next:** Upload the MAC address reader to both boards

## 2026-12-21