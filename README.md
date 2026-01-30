# Mini Unix Shell with Job Control

## Overview
This project is a **Unix-like command-line shell** implemented in C that supports **job control**, similar to how real shells like `bash` work internally.

The shell allows users to execute commands in the foreground and background, manage running jobs, and handle Unix signals such as `Ctrl+C` and `Ctrl+Z`.

This project focuses on **core Operating System concepts** including process management, signals, and process groups.

---

## Features
- Execute external commands using `fork()` and `exec()`
- Foreground and background execution (`&`)
- Job control commands:
  - `jobs` – list active jobs
  - `fg <job_id>` – bring job to foreground
  - `bg <job_id>` – resume job in background
- Signal handling:
  - `Ctrl+C` (SIGINT)
  - `Ctrl+Z` (SIGTSTP)
  - Proper handling of terminated and stopped processes (SIGCHLD)
- Zombie process cleanup
- Process group management using `setpgid()`

---

## OS Concepts Demonstrated
- Process creation (`fork`)
- Program execution (`execvp`)
- Process synchronization (`waitpid`)
- Process groups
- Signal handling
- Job scheduling at user level
- Foreground vs background execution
- Zombie and stopped processes

---

