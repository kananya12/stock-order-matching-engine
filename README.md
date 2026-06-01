## Stock Order Matching Engine

A simplified stock market order matching system implemented in C, built as a course project for Programming Applications for ECE — University of Houston (Spring 2026).

## Overview

This program simulates a real-world financial matching engine similar to those used by NASDAQ and NYSE. It processes buy and sell orders in real time, matches trades based on price and timing rules, and handles edge cases like order cancellations, modifications, expirations, and invalid inputs.

## Features

- Add, cancel, and modify stock orders
- Automatic order matching based on price priority
  - BUY orders match with lowest-price SELL orders
  - SELL orders match with highest-price BUY orders
  - Tie-breaking by earliest timestamp (first come first serve)
- Partial order matching supported
- Order expiration via time-to-live (TTL)
- Input validation with descriptive error messages
- Query system to display all pending orders grouped by symbol
- Supports stocks: AAPL, MSFT, GOOGL, AMZN, TSLA

## How It Works

The system reads commands from an `input.txt` file. Each line is one of the following commands:

```
ADD id=1 AAPL BUY pr=100 qty=5 time=1 ttl=5
CANCEL id=1 time=3
MODIFY id=1 pr=95 qty=3 time=4
QUERY time=5
```

## Sample Input/Output

**Input:**
```
ADD id=1 AAPL BUY pr=100 qty=5 time=1 ttl=5
ADD id=2 AAPL SELL pr=95 qty=3 time=2 ttl=5
QUERY time=3
```

**Output:**
```
Matched order id-1, order id-2, quantity: 3
AAPL: pending BUY orders: (id=1, qty=2), pending SELL orders: none
```

## Implementation Details

- Built in C using a singly linked list to store the order book
- Dynamic memory allocation with proper deallocation to prevent memory leaks
- File-based input processing
- Input validation handles malformed commands, invalid symbols, negative values, duplicate IDs, and non-existent order references

## How to Run

```bash
gcc project1.c -o matching_engine
./matching_engine
```

Make sure your input commands are in a file named `input.txt` in the same directory.

## Bug Fixes & Testing

This project went through a three-stage development process:

- **Stage 1 (Blue Team):** Designed and implemented the matching engine
- **Stage 2 (Red Team):** Another student attempted to break the system and identified 3 bugs
- **Stage 3 (Fix Phase):** All bugs identified and resolved:
  - Fixed missing symbol display after order expiration — implemented dynamic symbol tracking so symbols appear in query output even after all their orders are removed
  - Fixed incomplete matching for large buy orders — updated matching loop to repeatedly search for additional sell orders until buy quantity reaches zero or no sell orders remain
  - Fixed missing symbol display after full order matching — resolved by the same dynamic symbol tracking fix as above

The matching logic follows price-priority specification — BUY orders match with lowest-price SELL orders first, with timestamp as tiebreaker — which differs from input-order matching.

## Skills Demonstrated

- C programming — structs, pointers, linked lists
- Dynamic memory management (malloc/free)
- File I/O
- Input validation and error handling
- Algorithm design — price-priority matching logic
- Software testing and debugging through a red team review process
