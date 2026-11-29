# Bus Reservation Management System in C

## Overview
The Bus Reservation Management System is a menu-driven console application developed using the C programming language. It simulates a basic bus ticket booking process and manages passenger reservation records.

## Features
- Book bus tickets
- Generate unique ticket IDs
- Assign seats to passengers
- Display all booking records
- Search bookings using ticket ID
- Cancel existing reservations
- Check available seats
- Store booking records using binary file handling

## Technologies Used
- C Programming
- Structures
- Functions
- Loops and Conditional Statements
- File Handling
- Searching

## How to Run

Compile the program:

`gcc main.c -o bus`

Run on Linux or macOS:

`./bus`

Run on Windows:

`bus.exe`

## Data Storage
Booking records are stored in `bus_bookings.dat`. The program uses binary file operations to save and retrieve passenger information.

## Learning Outcomes
This project helps practise:
- Structure-based data management
- File reading and writing
- Searching and deleting records
- Seat availability checking
- Menu-driven programming

## Project Limitations
- This is an educational simulation, not a real bus booking service.
- It supports one simulated bus with 40 seats.
- It does not include online payments or live seat synchronization.

## Author
Developed as part of my C Programming practice and GitHub portfolio.
