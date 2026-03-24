# Pizzeria Order Simulation (C, POSIX Threads)

## Description
Simulated a multi-threaded pizzeria system where multiple customer orders are processed concurrently, ensuring correct handling without race conditions.

## Technologies
- C
- POSIX Threads (pthreads)

## My Contributions
- Implemented threads to handle simultaneous customer orders
- Used synchronization mechanisms to safely manage shared resources
- Verified correctness with test cases and console output

# How to Run
The program expects 2 command-line arguments: `<number_of_customers>` `<number_of_orders>`.  

Example:
```bash
./pizzeria 5 10