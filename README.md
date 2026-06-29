# Library Management System

A console-based library management system written in C, using linked lists for in-memory data and CSV files for persistence.

## Features

- **Authors** — add, update, delete and list authors (singly linked list)
- **Students** — add, update, delete and list students (doubly linked list), with a score/penalty field
- **Books** — manage books and their individual copies (each copy tracked by a tag number)
- **Borrow / Return** — borrow and return book copies with date tracking
- **Loan records** — keep a history of borrow/return transactions
- **Overdue penalties** — compute the day difference between dates and flag penalized students
- **Persistence** — all data is stored in and loaded from CSV files

## Data Files

| File | Description |
|------|-------------|
| `Kitaplar.csv` | Books and copies |
| `yazarlar.csv` | Authors |
| `Ogrenciler.csv` | Students |
| `KitapYazar.csv` | Book–author relations |
| `OduncIslemler.csv` | Borrow/return transactions |

## Build & Run

```bash
gcc 23011088.c -o library
./library
```

The program is menu driven; navigate through the author, student and book menus from the main menu.
