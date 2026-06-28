# Task 2: Algorithms & Problem Solving

## Goal
Solve algorithmic problems demonstrating sorting, searching, and dynamic programming approaches.

## Algorithms Implemented & Why

### 1. Merge Sort (sorting)
- Chosen because it has a guaranteed O(n log n) time complexity in all cases
  (unlike quicksort's O(n²) worst case), making it reliable for benchmarking.
- Time Complexity: O(n log n)
- Space Complexity: O(n)

### 2. Binary Search (searching)
- Chosen for its O(log n) lookup time on sorted data, far faster than linear search.
- Time Complexity: O(log n)
- Space Complexity: O(1)
- Requires the array to be sorted first (handled via Merge Sort).

### 3. Knapsack (dynamic programming)
- Classic DP problem: maximize value within a weight capacity, each item used at most once.
- Time Complexity: O(n * capacity)
- Space Complexity: O(n * capacity)

## Test Cases
- Merge Sort: small fixed array {38, 27, 43, 3, 9, 82, 10}
- Binary Search: searches for a present value (43) and an absent value (99)
- Knapsack: weights {2,3,4,5}, values {3,4,5,6}, capacity 5

## Runtime Measurement
Measured Merge Sort and Binary Search across input sizes: 1,000 / 5,000 / 10,000 / 50,000 / 100,000
(random arrays, fixed seed for reproducibility). See output.png for actual timings.

## Build & Run
g++ -O2 task2.cpp -o task2
./task2

## Environment
- Compiler: g++ (GCC), -O2 optimization flag used for fair timing

## Sample Output
=== 1. Merge Sort  ===
Before: 38 27 43 3 9 82 10 
After:  3 9 10 27 38 43 82 

=== 2. Binary Search ===
Searching for 43 in sorted array -> Found at index 5
Searching for 99 in sorted array -> Not found

=== 3. Knapsack  ===
Weights: 2 3 4 5 | Values: 3 4 5 6 | Capacity: 5
Maximum value achievable: 7

=== Runtime Measurement: Merge Sort on different input sizes ===
Input size: 1000 | Time taken: 1419 microseconds
Input size: 5000 | Time taken: 6125 microseconds
Input size: 10000 | Time taken: 9011 microseconds
Input size: 50000 | Time taken: 58434 microseconds
Input size: 100000 | Time taken: 82472 microseconds

=== Runtime Measurement: Binary Search on different input sizes ===
Input size: 1000 | Time taken: 0 nanoseconds
Input size: 5000 | Time taken: 0 nanoseconds
Input size: 10000 | Time taken: 0 nanoseconds
Input size: 50000 | Time taken: 0 nanoseconds
Input size: 100000 | Time taken: 0 nanoseconds