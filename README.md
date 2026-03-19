# Banking System Simulator 🏦

A command-line banking system built in **C++** demonstrating core Object-Oriented Programming principles — abstraction, encapsulation, inheritance, and polymorphism.

## Features

- Create **Savings**, **Current**, and **Fixed Deposit** accounts
- Deposit, Withdraw, Transfer between accounts
- Minimum balance enforcement on Savings accounts
- Withdrawal lock on Fixed Deposit accounts
- Monthly interest application (polymorphic — each account type has its own rate)
- Transaction history with timestamps
- File-based persistence (each account saved to disk)
- Exception handling for invalid operations

## OOP Concepts Demonstrated

| Concept | Where Used |
|---|---|
| **Abstraction** | `Account` is an abstract base class with pure virtual methods |
| **Encapsulation** | Balance and transactions are private; accessed via methods only |
| **Inheritance** | `SavingsAccount`, `CurrentAccount`, `FixedDepositAccount` extend `Account` |
| **Polymorphism** | `withdraw()` and `applyInterest()` behave differently per account type |
| **Static members** | `MIN_BALANCE` in `SavingsAccount` is a class-level constant |
| **Exception handling** | `invalid_argument`, `runtime_error` used throughout |

## Tech Stack

- Language: C++ (C++17)
- Concepts: OOP, STL (vector, string), File I/O, Exception Handling

## How to Run

```bash
g++ -std=c++17 main.cpp -o banking
./banking
```

## Project Structure

```
banking_system/
├── main.cpp          # All source code (Account, Bank, main)
├── accounts/         # Auto-created: stores account data as .txt files
└── README.md
```

## Sample Interaction

```
Welcome to Abdul's National Bank

╔══════════════════════════════╗
║     BANKING SYSTEM MENU      ║
╠══════════════════════════════╣
║ 1. Create Account            ║
║ 2. Deposit                   ║
...

Type (SAVINGS/CURRENT/FD): SAVINGS
Holder Name: Abdul Basit
Initial Balance: 5000
✓ Account created: ACC1001 (SAVINGS)
```

## Author

**Abdul Basit Khan** — B.Tech CSBS, NIET Greater Noida  
[LinkedIn](https://www.linkedin.com/in/abdulbasitkhan) | [LeetCode](https://leetcode.com/u/Abdulbasitkhan/)
