# Bank Management System (C++)

A console-based Bank Management System built using C++. This application allows for managing client records and performing basic financial transactions with persistent data storage.

## Features
- **Client Management:** Comprehensive CRUD operations (Create, Read, Update, Delete) for client profiles.
- **Transaction Module:** Support for deposits and withdrawals with real-time balance validation.
- **Data Persistence:** All client data is stored in a flat-file database (`Cleints.txt`) to ensure information is retained after the program exits.
- **Reporting:** View detailed client lists and total bank balances.
- **Search:** Efficiently find specific client records using their Account Number.

## Technical Implementation
- **Data Structure:** Utilizes `struct` for client modeling and `vector` for dynamic memory management.
- **File I/O:** Uses the `fstream` library to parse and write data using a custom delimiter (`#//#`).
- **Logic Flow:** Implements `enum` for clean menu navigation and switch-case logic for modularity.

## Data Format
Records are stored in the following format within the text file:
`AccountNumber#//#PinCode#//#ClientName#//#PhoneNumber#//#AccountBalance`

## Setup and Installation
1. Ensure you have a C++ compiler installed (e.g., GCC or MSVC).
2. Clone this repository or download the source code.
3. Open the project in **Visual Studio** or any C++ IDE.
4. Verify that the `Cleints.txt` file is in the same directory as the executable, or the program will create it upon the first entry.
5. Build and run the application.

## Future Enhancements
- Implementation of a secure Login System with multi-level permissions.
- Support for transaction history logs (date and time).
- Refactoring the codebase to Object-Oriented Programming (OOP) principles.

---
**Developer:** [Haytham Saleh]
