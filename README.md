# Text Auto-Completion System (C - Trie)

**Authors:** Logeswaran, Muthuganesh  
**Language:** C (console)  
**SDG Link:** SDG 9 — Industry, Innovation and Infrastructure

## Project Overview
This small project implements a text auto-completion system using the Trie data structure in C.
It reads a list of words from `words.txt` into a Trie and provides an interactive console interface
where you can type a prefix and receive suggestions.

## Files in this repository
- `main.c` — console interface and program entry point  
- `trie.h` / `trie.c` — Trie implementation (insert, search, suggestions)  
- `words.txt` — initial word list (editable)  
- `Makefile` — build helper (for GCC/MinGW)  
- `README.md` — this file

## How to compile (Windows - using MinGW / GCC)
1. Install MinGW or another GCC toolchain for Windows (e.g., TDM-GCC).
2. Open **Command Prompt** and navigate to the project folder.
3. Build with:
```
gcc -o TextAutoComplete main.c trie.c
```
or, if `make` is available, run:
```
make
```

## How to run
From the project folder:
```
TextAutoComplete.exe
```
Then follow on-screen prompts. Example commands:
- Type `pro` → shows suggestions like "project", "program", "progress"  
- `:add <word>` → add a new word at runtime (not persisted to file)  
- `:exit` → quit

## Editing the word list
Add or remove words in `words.txt`. On next program run the list will be loaded into the Trie.

## GitHub / Submission
1. Create a new repository on GitHub (e.g., `TextAutoComplete_C_Project`).
2. Upload the project folder or the ZIP provided.
3. Add a short description and commit.

## External resources / More words
For more word lists and vocabulary resources, see Wikipedia (useful starting pages):
- https://en.wikipedia.org/wiki/Category:English_words

## Notes & Extensions
- This simple implementation handles only English letters (A–Z). Non-letter characters are skipped.
- Suggestions are returned in lexicographic order up to a limit (default 10).
- Extensions: persist additions to `words.txt`, support case-preserving output, improve Unicode support.

---

**If you want**, I can also:
- Add persistence (save new words back to `words.txt`)  
- Create a Makefile target for Windows (`.exe`) and a batch file to run easily  
- Provide step-by-step Git command-line instructions for Windows PowerShell/Git Bash
