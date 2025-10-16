Order Matching Engine (C++ Implementation)

A simple, fast, and scalable Limit Order Book (LOB) matching engine implemented in modern C++.

🎯 Project Goal and Problem Statement

The Problem

Financial exchanges rely on high-performance Order Matching Engines to facilitate trading. 
These systems must handle high volumes of incoming orders and execute trades instantly based on strict rules.

The core challenge is efficiently maintaining a sorted book of buy and sell orders and applying the correct Price-Time Priority matching logic.

The Goal

To implement a fundamental Limit Order Book that correctly manages resting orders and processes incoming limit orders by applying the Price-Time priority rule:
Price Priority: Best price executes first (highest bid for buy, lowest offer for sell).
Time Priority: Orders at the same price are matched in the order they were received (First-In, First-Out, or FIFO).

💻 Core Implementation Details

The engine is built around the OrderBook class, which manages the two sides of the market: the Buy side (Bids) and the Sell side (Offers).

Data Structures for the Order Book
The selection of data structures is critical for high performance:
![alt text](image-2.png)

Matching Logic

Incoming Order: An order is either a taker (if it crosses the spread and matches immediately) or a maker (if it rests in the book).
Trade Price: When a match occurs, the trade executes at the price of the resting order (the order already waiting in the book).
Quantity: The trade size is the minimum of the quantities of the incoming order and the resting order.
Order Persistence: Any remaining quantity on the incoming order is then added to the appropriate price level in the book as a new resting order.

🚀 How to Build and Run

This project uses standard C++ and can be compiled using a basic C++ compiler (like g++ or Clang).

Prerequisites
A C++ compiler (g++ is assumed).
C++11 standard or newer.

Compilation
Navigate to the project root directory in your terminal and compile the source files together:
g++ -std=c++17 main.cpp OrderBook.cpp -o engine

Execution
Run the compiled executable:  ./engine
The main.cpp file contains example orders to demonstrate how orders are placed, matched, and how the order book and trade history are updated.

✨ Future Enhancements

The current implementation provides a solid foundation but can be expanded with features essential to production-grade engines:

Market Orders: Orders that execute immediately against the best available price regardless of their specified price.

Order Cancellation/Modification: Implementing functionality to remove or update resting orders in the book.

Performance Optimization: Replacing std::map with a specialized data structure (like a std::unordered_map backed by a balanced binary search tree) for better lookup efficiency, or using integer-based price representation instead of double to avoid floating-point issues.


