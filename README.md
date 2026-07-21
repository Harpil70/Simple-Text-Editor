# Simple Text Editor Buffer

## Overview
The **Simple Text Editor Buffer** is a C program that simulates the basic functionality of a text editor using a **Doubly Linked List**. Each node in the list represents one line of text, allowing efficient insertion and deletion of lines while maintaining their order.

This project demonstrates the practical use of dynamic memory allocation, pointers, and doubly linked list operations in C.

---

## Features
- Insert a new line at the beginning, after any line, or at the end.
- Delete any existing line.
- Display all lines with line numbers.
- Dynamic memory allocation for storing text.
- Menu-driven user interface.

---

## Data Structure Used
### Doubly Linked List
Each node contains:
- A dynamically allocated string (line of text)
- Pointer to the previous node
- Pointer to the next node

The editor maintains:
- Head pointer
- Tail pointer
- Total number of lines

---

## Project Structure

```
TextEditorBuffer
│
├── Node
│   ├── line
│   ├── prev
│   └── next
│
├── Functions
│   ├── create_node()
│   ├── insert_after()
│   ├── delete_line()
│   ├── display_buffer()
│   └── read_line()
│
└── main()
```

---

## Functions

### create_node()
Creates a new node and dynamically allocates memory for the input text.

### insert_after()
Inserts a new line:
- At the beginning (line number = 0)
- After the specified line
- At the end if the line number exceeds the current size

### delete_line()
Deletes the specified line from the buffer and updates the links accordingly.

### display_buffer()
Prints all stored lines along with their line numbers.

### read_line()
Reads an entire line of text, including spaces, and removes the trailing newline character.

---

## How to Compile

Using GCC:

```bash
gcc text_editor.c -o text_editor
```

Run the program:

```bash
./text_editor
```

On Windows:

```bash
gcc text_editor.c -o text_editor.exe
text_editor.exe
```

---

## Sample Output

```
Simple Text Editor Buffer
------------------------

Menu:
1. Insert line
2. Delete line
3. Display buffer
4. Exit

Enter choice (1-4): 1
Enter line number to insert after (0 to insert at start, >0 to append): 0
Enter line text: Hello World

Line inserted.

Line 1: Hello World
```

---

## Applications
- Simple text editors
- Line-based document management
- Undo/redo systems (with additional modifications)
- Learning linked list implementation
- Dynamic memory management practice

---

## Concepts Demonstrated
- Doubly Linked Lists
- Dynamic Memory Allocation (`malloc`, `free`)
- String Handling
- Pointer Manipulation
- Menu-Driven Programming
- Modular Programming in C

---

## Limitations
- Maximum input length per line is 99 characters.
- Data is not saved to a file.
- No editing of existing lines.
- No search or replace functionality.
- Memory cleanup on program exit is not implemented.

---

## Possible Future Enhancements
- Save and load text files.
- Edit existing lines.
- Search and replace text.
- Undo and redo operations.
- Copy, cut, and paste functionality.
- Better input validation.
- Automatic memory cleanup before program exit.

---

## Author
Developed as a C programming project to demonstrate the implementation of a simple text editor buffer using a **Doubly Linked List**.
