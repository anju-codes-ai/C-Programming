# Billing and Invoice Management System in C

## Overview
The Billing and Invoice Management System is a menu-driven console application developed using the C programming language. It helps manage customer invoices, calculate item costs, apply discounts, and calculate the final bill.

## Features
- Create customer invoices
- Add multiple items to an invoice
- Calculate item-wise amounts
- Calculate subtotal and discount
- Apply a sample 5% tax rate
- Generate a unique invoice ID
- Search invoices by ID
- Display all saved invoices
- Store invoice records using binary file handling

## Technologies Used
- C Programming
- Structures
- Arrays
- Functions
- Loops and Conditional Statements
- File Handling

## How to Run

1. Clone or download this repository.
2. Open the project folder in VS Code.
3. Compile the source file:

   `gcc main.c -o billing`

4. Run the program:

   `./billing`

   On Windows:

   `billing.exe`

## Data Storage
Invoice records are stored in `invoices.dat` using binary file handling. The records remain available when the program is closed and reopened on the same system.

## Learning Outcomes
This project demonstrates how to:
- Organize invoice data using structures.
- Manage multiple items using arrays.
- Perform billing calculations.
- Use functions to organize program logic.
- Store and retrieve records using binary files.

## Important Note
This is an educational console-based project. The 5% tax rate is a sample value and does not represent an official tax calculation or a legally compliant invoicing system.

## Author
Developed as part of my C Programming practice and GitHub portfolio.
