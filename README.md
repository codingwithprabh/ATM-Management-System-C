# 🏦 ATM Management System in C

A console-based ATM Management System developed using C, featuring two implementation levels. The project starts with basic ATM operations and progresses to an advanced version with file handling, persistent account data, PIN management, and transaction history.

---

## 📌 Project Overview

This project is divided into two levels to demonstrate the progression of C programming concepts and application development.

### 🟢 Level 1 – Basic ATM System

A simple ATM simulation that performs essential banking operations.

**Features:**
- PIN-based login authentication
- Maximum 3 login attempts
- Check account balance
- Deposit money
- Withdraw money
- Input validation
- Insufficient balance checking
- Menu-driven interface

**Concepts Used:**
- Functions
- Conditional Statements
- Loops
- Global Variables
- User Input Handling
- Input Validation

**Source Code:** `Level-1-Basic/atm_basic.c`

---

### 🔵 Level 2 – Advanced ATM System with File Handling

An enhanced version of the basic ATM system that introduces file handling and persistent data storage.

**Features:**
- PIN-based login authentication
- Maximum 3 login attempts
- Check account balance
- Deposit and withdraw money
- Change PIN functionality
- Transaction history
- Stores account balance and PIN in `account.txt`
- Records transactions in `transactions.txt`
- Loads saved account information when the program starts
- Displays the five most recent transactions
- Input validation

**Concepts Used:**
- Functions
- Structures
- Arrays
- Strings
- File Handling
- Data Persistence
- Input Validation

**Source Code:** `Level-2-File-Handling/atm_advanced.c`

---

## 📂 Project Structure

```text
ATM-Management-System-C/
│
├── Level-1-Basic/
│   └── atm_basic.c
│
├── Level-2-File-Handling/
│   └── atm_advanced.c
│
├── README.md
└── .gitignore
```

**Note:** Level 2 automatically creates `account.txt` and `transactions.txt` when required. These files store account information and transaction records locally.

---

## ⚙️ Requirements

- C Compiler (GCC recommended)
- Visual Studio Code or any C-compatible IDE
- Windows, Linux, or macOS

---

## ▶️ How to Run

### Level 1 – Basic Version

**Compile:**

```bash
gcc atm_basic.c -o atm_basic
```

**Run on Windows:**

```bash
atm_basic.exe
```

**Run on Linux/macOS:**

```bash
./atm_basic
```

### Level 2 – Advanced Version

**Compile:**

```bash
gcc atm_advanced.c -o atm_advanced
```

**Run on Windows:**

```bash
atm_advanced.exe
```

**Run on Linux/macOS:**

```bash
./atm_advanced
```

Run the Level 2 executable from its project folder so its data files are created in the expected location.

---

## 🔐 Default Login Credentials

| Credential | Default Value |
|---|---|
| PIN | `1234` |
| Initial Balance | `1000.00` |

**Note:** Level 2 allows users to change their PIN. The updated PIN and account balance are saved for future sessions.

---

## 🎯 Learning Objectives

Through this project, I practised:

- Understanding functions and modular programming in C.
- Implementing basic banking operations.
- Working with structures, arrays, and strings.
- Handling user input and validating data.
- Understanding file handling in C.
- Storing and retrieving persistent account information.
- Maintaining transaction records using files.

---

## 👨‍💻 Author

**Prabhjot Singh**

B.Tech CSE (AI/ML) | Aspiring Software Engineer

GitHub: [@codingwithprabh](https://github.com/codingwithprabh)

---

## ⚠️ Disclaimer

This project is developed for educational purposes only. It is a basic banking simulation and does not implement real banking security. The PIN is stored in plain text in Level 2, so it should not be used for actual financial accounts.

---

<div align="center">

### ⚡ Learn. Build. Improve. Repeat.

**Thanks for visiting this project!**

</div>
