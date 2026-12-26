# Book Management System (C)

A menu-driven console program to manage book records.

## Features
- Add and remove books
- Search by Book ID or Book Name
- Show books by author or category
- Update price and rating
- Sort by price or rating (low to high, high to low)
- Show top 3 books by price or rating
- Display all books

## Concepts used
Structures, arrays, functions, strings (`strcmp`), `switch`, loops and bubble sort.

## How to run
```
gcc BookManagementSystem.c -o book
./book
```
On Windows, run `book.exe`.

## Limitations
- Stores up to 100 books in memory; data is lost when the program closes.
- Names must be under 100 characters and category under 50 characters.
- Search is case-sensitive.
- Enter only numbers for ID, price, rating and menu choice. Text there stops the program.
