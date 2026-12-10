# Inverted Search

## Description

A C-based project that uses a Hash Table and Linked Lists to search for words across multiple text files and keep track of their occurrences.

## Features

- Accepts multiple `.txt` files through command-line arguments.
- Validates file extensions and checks whether files exist or are empty.
- Creates an inverted index using a Hash Table.
- Stores words along with their corresponding filenames and word counts.
- Searches for a word and displays the files in which it appears.
- Displays the complete database.
- Saves the database into a file named `update.txt`.
- Loads a previously saved database when required.
- Handles duplicate filenames while accepting input files.

## Data Structures Used

**1. Hash Table**

- Uses an array of 26 entries to store words based on their first alphabet.
- Each index represents a letter from `a` to `z`.
- Each index points to a linked list of words.

**2. Main Node**

Stores:
- Word
- Number of files containing the word.
- Pointer to the next main node.
- Pointer to the subnode list.

**3. Sub Node**

Stores:
- Filename.
- Number of times the word appears in that file.
- Pointer to the next subnode.

## How It Works

The program reads the input text files and extracts words one by one. Each word is converted to lowercase and stored in the Hash Table based on its first character.

If the word already exists, its corresponding filename and word count are updated. If the word is found in a new file, a new subnode is added to maintain the file details.

The database can also be saved into `update.txt` and loaded again using the update option.

## Compilation

Compile the project using:

```bash
make
```

To remove generated object files, executable, and saved database:

```bash
make clean
```

## Execution

Pass one or more text files as command-line arguments.

```bash
./inverted_search file1.txt file2.txt file3.txt
```

## Menu Options

1. **Create Database** – Reads the input files and creates the inverted index.
2. **Display Database** – Displays all words along with their file details and occurrence counts.
3. **Update Database** – Loads the previously saved database from `update.txt`.
4. **Search Database** – Searches for a word and displays its file details.
5. **Save Database** – Saves the current database into `update.txt`.
6. **Exit** – Terminates the program.

## Concepts Learned

- Hash Table implementation.
- Singly Linked List manipulation.
- Dynamic Memory Allocation using `malloc()` and `free()`.
- Working with Structures and Pointers.
- File Handling in C.
- String handling and comparison.
- Command-Line Argument Validation.
- Searching and organizing data efficiently.
- Modular programming and Makefile usage.
