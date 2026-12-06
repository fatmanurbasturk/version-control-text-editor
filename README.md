# Version Control Text Editor in C

A line-based text editor written in C using a doubly linked list (TextBuffer) for text storage and a stack (undo_stack) for LIFO undo operations.

## Build and Run

    gcc -Wall -Wextra -std=c11 main.c editor.c -o editor
    ./editor

## Technical Article
Read the detailed walkthrough on Medium: **[From Theory To Terminal: Writing A Line-Based Text Editor In Pure C](https://medium.com/@fatmanurbasturk2006/from-theory-to-terminal-writing-a-line-based-text-editor-in-pure-c-055ff7e492ab)**
