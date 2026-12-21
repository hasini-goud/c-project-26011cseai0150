# Expense Tracker with Category File Export

## What it does
A menu-based C program that records expenses (date, category, amount, description) in an array of structures. It shows a ledger with totals per category and overall, and exports the ledger to a text file.

- `struct Expense` contains a nested `struct Date`
- `totalSpending()` and `categoryTotal()` calculate the totals
- `exportLedger()` writes the file using `fprintf`
- Category names are not case-sensitive

## How to compile and run
    gcc -std=c11 expense_tracker.c -o tracker -lm
    ./tracker

## Sample input
    1
    2026-12-21
    Food
    12.50
    Lunch
    2
    4
    ledger.txt
    5

## Sample output (ledger.txt)
    EXPENSE LEDGER

    DATE       CATEGORY  DESCRIPTION     AMOUNT
    2026-12-21 Food      Lunch            12.50

    TOTALS BY CATEGORY
    Food                        12.50
    OVERALL TOTAL               12.50

## Limitations
Holds up to 100 expenses. Data is not reloaded after the program closes.
