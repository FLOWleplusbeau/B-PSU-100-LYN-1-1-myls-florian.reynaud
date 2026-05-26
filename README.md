<div align="center">

# my_ls
### Epitech - Unix System Programming | Year 1

![Language](https://img.shields.io/badge/language-C-blue?style=for-the-badge)
![Year](https://img.shields.io/badge/year-2023-lightgrey?style=for-the-badge)
![Grade](https://img.shields.io/badge/grade-15%2F19_tests-yellow?style=for-the-badge)

</div>

A reimplementation of the `ls` command using POSIX system calls. The goal was to understand how a real filesystem listing tool works under the hood — `opendir`, `readdir`, `lstat`, and all the `stat` fields that power the long format output.

## Flags

`-a` shows hidden files (names starting with `.`). `-l` switches to long format. `-R` recurses into subdirectories. `-t` sorts by modification time instead of name. `-r` reverses the sort order. Flags can be combined freely.

## How it works

```
ls.c                    main entry point, dir listing logic
param.c                 flag parsing into a parameters struct
file_array.c            file count, bubble sort (by name or mtime)
file_type_and_permissions.c   stat mode decoding, rwx output
recursive_dir.c         -R traversal
```

The program opens the target directory with `opendir`, reads entries with `readdir`, then calls `lstat` on each file to get metadata. Files are collected into a stack array and sorted before being printed. For the long format, each entry gets the type character, permission string, link count, owner, group, file size, modification time, and name.

Permission bits are extracted from `sb->st_mode` by masking `S_IRUSR`, `S_IWUSR`, etc. for each of the three groups (owner, group, others), converted to a 3-digit octal-style int, and then dispatched to a switch that prints the `rwx` string. Not the most compact approach, but very explicit.

## Building

```bash
make
./my_ls              # list current directory
./my_ls -la /tmp     # long format with hidden files
./my_ls -Rt .        # recursive, sorted by mtime
```

## A few things worth noting

The `total:` line before long format output requires summing `sb->st_blocks` for every file in the directory, including hidden ones when `-a` is active. `st_blocks` counts 512-byte blocks, so dividing by 2 gives the 1024-byte block count that `ls` reports.

Sorting is bubble sort across the whole array. Time-based sort compares `sb->st_mtime` between adjacent entries via separate `lstat` calls during each swap pass — not the most efficient approach for large directories, but it works correctly.

The crash on some edge cases cost a few tests. Most likely a missing null check somewhere in the recursive traversal or when handling files with unusual metadata.

---

Built as part of my Epitech curriculum (Promo 2028).
Check the rest of my projects at [github.com/FLOWleplusbeau](https://github.com/FLOWleplusbeau).
