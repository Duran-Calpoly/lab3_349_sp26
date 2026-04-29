# Lab 3: Dynamic Programming

**CS 349: Analysis of Algorithms — Spring 2026**

Lab 3 introduces **Greedy Algorithms and Dynamic Programming** through a 6-day cumulative lab. As in the earlier labs, the goal is not just to make the code work. The goal is to **measure, analyze, and explain** why different algorithmic approaches behave differently.

This lab begins with a greedy algorithm that is fast and simple but not always correct, then moves into dynamic programming techniques that avoid repeated work, trade time for memory, and scale better on structured problems.

---

## 📅 Lab Schedule (4/29 – 5/11)

This is a **6-day cumulative lab**. Each day focuses on one core topic from the unit. You are expected to complete the daily task and receive a **physical sign-off** before the end of the lab period.

| Date | Day   | Topic                          | Key Measurement                               |
| ---- | ----- | ------------------------------ | --------------------------------------------- |
| 4/29 | Day 1 | Greedy Coin Handler            | Number of target values where greedy is wrong |
| 5/1  | Day 2 | Fibonacci Comparisons          | Number of function calls                      |
| 5/4  | Day 3 | 0/1 Knapsack                   | Memory used by the DP table                   |
| 5/6  | Day 4 | Edit Distance                  | Number of DP table cells filled               |
| 5/8  | Day 5 | Longest Increasing Subsequence | Runtime                                       |
| 5/11 | Day 6 | DP on Trees                    | Runtime                                       |

---

## 📝 The Sign-Off Protocol

Just like the earlier labs, your grade is tracked via a **Physical Sign-Off Sheet**.

### Complete the Task

Read the provided code, run the required tests, and generate the required measurement data for the day.

### Analysis

Be ready to explain your results. You should expect one or two follow-up questions about:

* correctness
* time complexity
* memory behavior
* why one algorithm behaves differently than another

### Signature

Once I am satisfied with your explanation and results, I will sign your sheet.

### Final Submission

On **May 11, 2026**, you will turn in your fully completed and signed sheet. Do not lose this paper.

---

# 🚀 Day 1 (4/29): Greedy Coin Handler

Today’s goal is to study a greedy algorithm that is **fast and simple**, but not always correct.

You are provided with working code for a greedy coin-change algorithm and a dynamic programming algorithm that computes the true minimum-coin solution.

We will compare the same greedy coin-change algorithm on two coin systems:

* **U.S. coins:** `{1, 5, 10, 25}`
* **Non-canonical coins:** `{1, 3, 4}`

The greedy rule is:

> Repeatedly take the largest coin denomination that does not exceed the remaining amount.

For each target value, the measurement program compares the greedy solution against the **true minimum-coin solution**.

---

## 🎯 Today’s Goals

* Read and trace the provided greedy coin-change code
* Run the provided tests and verify the expected behavior
* Run the measurement program on two different coin systems
* Explain why greedy succeeds on one system and fails on the other

---

## ✅ Task 1: Read the Code and Run the Tests

Open the following files:

* `algorithms.h`
* `algorithms.cc`
* `test.cc`

Your job today is **not** to implement the algorithm from scratch. Instead, you should:

* read the greedy coin-change function
* identify the greedy rule being used
* understand how the optimal DP solver is being used for comparison
* run the tests and verify that the program behaves as expected

### What to look for

As you read the code, make sure you understand:

* how the greedy algorithm chooses the next coin
* why the order of denominations matters
* how the DP solver determines the true minimum number of coins
* why the test case with `{1,3,4}` and target `6` is important

### Compile and run the logic test

```bash
g++ -std=c++17 algorithms.cc test.cc -o test_runner && ./test_runner
```

---

## ⏱️ Task 2: Run the Measurement Program

Now open `day1.cc`.

This program tests a range of target values and compares:

* the number of coins returned by the greedy algorithm
* the number of coins returned by the optimal dynamic programming solution

It does this for both:

* U.S. coins
* `{1,3,4}`

### Primary Measurement

**Number of target values where greedy is wrong**

Your job is to run the measurement program, inspect the output, and determine:

* how many targets greedy gets wrong for U.S. coins
* how many targets greedy gets wrong for `{1,3,4}`

### Compile and run the measurement program

```bash
g++ -std=c++17 algorithms.cc day1.cc -o day1_runner && ./day1_runner
```

---

## 🧠 Reflection Questions

Be prepared to explain the following:

1. What exact greedy rule is the code using?
2. Why does greedy appear to work well on U.S. coins?
3. Why does the coin system `{1,3,4}` produce failures?
4. For the target value `6`, what solution does greedy return, and what solution is actually optimal?
5. Why is today’s measurement about **correctness**, not runtime?

---

## 🏁 Day 1 Sign-Off

To receive sign-off for Day 1, you must show:

* that you ran the provided tests successfully
* that you ran the measurement program successfully
* the number of target values where greedy fails for each coin system
* a short verbal explanation of why the failures occur

---

## 🚀 Day 2 (5/1): Fibonacci Comparisons

Today’s goal is to study one of the classic entry points into dynamic programming: the Fibonacci recurrence.

You are provided with three working implementations of Fibonacci:

* **naive recursive Fibonacci**
* **memoized recursive Fibonacci**
* **bottom-up Fibonacci**

All three compute the same mathematical function, but they do **not** behave the same way computationally.

The purpose of today’s lab is to measure how much repeated work each version performs.

---

## 🎯 Today’s Goals

* Read and trace three different Fibonacci implementations
* Run the provided tests and verify that all versions compute the same values
* Measure how much work each version performs
* Explain why the naive recursive version grows so quickly while the memoized and bottom-up versions stay efficient

---

## ✅ Task 1: Read the Code and Run the Tests

Open the following files:

* `algorithms.h`
* `algorithms.cc`
* `test.cc`

Your job today is **not** to implement Fibonacci from scratch. Instead, you should:

* read all three Fibonacci implementations
* identify how each one computes the recurrence
* understand how function calls are being counted
* run the tests and verify that all three versions return the same answers

### What to look for

As you read the code, make sure you understand:

* how the **naive recursive** version expands into repeated subproblems
* how the **memoized** version stores previously computed answers
* how the **bottom-up** version fills values iteratively from small to large
* how the program counts the amount of work performed by each version

### Compile and run the logic test

```bash
g++ -std=c++17 algorithms.cc test.cc -o test_runner && ./test_runner
```

---

## ⏱️ Task 2: Run the Measurement Program

Now open `day2.cc`.

This program runs the three Fibonacci implementations on increasing values of (n) and records how much work each one performs.

### Primary Measurement

**Number of function calls**

For the bottom-up version, the program counts the number of subproblem computations performed while filling the table.

Your job is to run the measurement program, inspect the output, and compare:

* naive recursive Fibonacci
* memoized Fibonacci
* bottom-up Fibonacci

### Compile and run the measurement program

```bash
g++ -std=c++17 algorithms.cc day2.cc -o day2_runner && ./day2_runner
```

---

## 🧠 Reflection Questions

Be prepared to explain the following:

1. Why does the naive recursive Fibonacci implementation make so many function calls?
2. What repeated subproblems are being recomputed in the naive version?
3. How does memoization reduce the number of calls?
4. Why does the bottom-up version avoid recursive explosion entirely?
5. Even though all three versions compute the same recurrence, why do they have such different measured behavior?

---

## 🏁 Day 2 Sign-Off

To receive sign-off for Day 2, you must show:

* that you ran the provided tests successfully
* that you ran the measurement program successfully
* the measured function-call counts for the three Fibonacci versions
* a short verbal explanation of why naive recursion grows so much faster than memoization and bottom-up dynamic programming

## 🚀 Day 3 (5/4): 0/1 Knapsack Problem

Today’s goal is to study one of the classic dynamic programming problems: **0/1 knapsack**.

You are provided with a working implementation of the standard **2D dynamic programming table** for 0/1 knapsack.

In this problem, each item has:

* a **weight**
* a **value**

and each item can be used **at most once**.

The goal is to compute the maximum total value that can fit in a knapsack of capacity (W).

Today, however, the main focus is not the optimal value itself. The main focus is the **memory cost** of the dynamic programming table.

---

## 🎯 Today’s Goals

* Read and trace the provided 0/1 knapsack implementation
* Understand what each DP table entry means
* Run the provided tests and verify the implementation
* Measure how the DP table grows as the knapsack capacity increases
* Explain why memory can become the limiting factor in a dynamic programming algorithm

---

## ✅ Task 1: Read the Code and Run the Tests

Open the following files:

* `algorithms.h`
* `algorithms.cc`
* `test.cc`

Your job today is **not** to implement 0/1 knapsack from scratch. Instead, you should:

* read the DP implementation
* identify the meaning of the table
* understand how the recurrence is being applied
* run the tests and verify that the code behaves as expected

### What to look for

As you read the code, make sure you understand:

* what `table[i][w]` represents
* why the table has `(n + 1)` rows and `(W + 1)` columns
* how the algorithm handles the choice to **take** or **not take** an item
* why the table must be large enough to store all subproblem answers
* how the memory estimate is being computed

### Compile and run the logic test

```bash id="ap5e9d"
g++ -std=c++17 algorithms.cc test.cc -o test_runner && ./test_runner
```

---

## ⏱️ Task 2: Run the Measurement Program

Now open `day3.cc`.

This program keeps the number of items fixed and increases the knapsack capacity (W). For each capacity, it reports the size of the dynamic programming table and estimates how much memory the table uses.

### Primary Measurement

**Memory used by the DP table**

Your job is to run the measurement program, inspect the output, and explain how the memory usage changes as (W) increases.

### Compile and run the measurement program

```bash id="jlwmkr"
g++ -std=c++17 algorithms.cc day3.cc -o day3_runner && ./day3_runner
```

---

## 🧠 Reflection Questions

Be prepared to explain the following:

1. What does each cell of the DP table represent?
2. Why does the table grow when the capacity grows, even if the number of items stays fixed?
3. Why can memory become the bottleneck before runtime becomes the main issue?
4. Why is the running time and memory usage of this algorithm described as depending on (n) and (W)?
5. Why does this help illustrate the idea of **pseudo-polynomial** behavior?

---

## 🏁 Day 3 Sign-Off

To receive sign-off for Day 3, you must show:

* that you ran the provided tests successfully
* that you ran the measurement program successfully
* the reported memory usage for several capacities
* a short verbal explanation of why the DP table becomes expensive as (W) grows


## 🚀 Day 4 (5/6): Edit Distance and Levenshtein Distance

Today’s goal is to study one of the most classic string dynamic programming problems: **edit distance**, also called **Levenshtein distance**.

You are provided with a working implementation of the standard **2D dynamic programming table** for edit distance.

Given two strings, the algorithm computes the minimum number of edits needed to transform one string into the other, where the allowed edits are:

* insert a character
* delete a character
* substitute one character for another

Today, the main focus is not just the final distance. The main focus is how the amount of work grows with the size of the **2D DP grid**.

---

## 🎯 Today’s Goals

* Read and trace the provided edit-distance implementation
* Understand what each DP table entry means
* Run the provided tests and verify the implementation
* Measure how the amount of work grows as the input strings get longer
* Explain why the number of table cells filled is the right measurement for this algorithm

---

## ✅ Task 1: Read the Code and Run the Tests

Open the following files:

* `algorithms.h`
* `algorithms.cc`
* `test.cc`

Your job today is **not** to implement edit distance from scratch. Instead, you should:

* read the dynamic programming implementation
* identify the meaning of the table
* understand how insert, delete, and substitute are represented in the recurrence
* run the tests and verify that the code behaves as expected

### What to look for

As you read the code, make sure you understand:

* what `table[i][j]` represents
* why the table has `(n + 1)` rows and `(m + 1)` columns
* how the algorithm handles insertion, deletion, and substitution
* why the first row and first column are base cases
* how the program counts the number of DP cells filled

### Compile and run the logic test

```bash
g++ -std=c++17 algorithms.cc test.cc -o test_runner && ./test_runner
```

---

## ⏱️ Task 2: Run the Measurement Program

Now open `day4.cc`.

This program runs edit distance on pairs of strings of increasing size and reports how many entries of the dynamic programming table are filled in.

### Primary Measurement

**Number of DP table cells filled**

Your job is to run the measurement program, inspect the output, and explain how the amount of work changes as the string lengths increase.

### Compile and run the measurement program

```bash
g++ -std=c++17 algorithms.cc day4.cc -o day4_runner && ./day4_runner
```

---

## 🧠 Reflection Questions

Be prepared to explain the following:

1. What does each cell of the edit-distance table represent?
2. Why does the table have one extra row and one extra column?
3. Why does the number of filled cells grow with both string lengths?
4. Why does doubling both string lengths cause much more than double the work?
5. Why is “number of DP table cells filled” a better measurement for today than just raw runtime?

---

## 🏁 Day 4 Sign-Off

To receive sign-off for Day 4, you must show:

* that you ran the provided tests successfully
* that you ran the measurement program successfully
* the reported number of DP table cells filled for several string sizes
* a short verbal explanation of why edit distance scales with the size of the 2D grid


## 🚀 Day 5 (5/8): Longest Increasing Subsequence (LIS)

Today’s goal is to study a problem for which we have **two correct algorithms** with very different performance behavior.

You are provided with two working implementations of the **Longest Increasing Subsequence (LIS)** problem:

* a standard **(O(n^2))** dynamic programming solution
* a faster **(O(n \log n))** solution

Both algorithms compute the same LIS length, but they do not scale the same way.

Today, the main focus is to measure how their **runtime** changes as the input size increases.

---

## 🎯 Today’s Goals

* Read and trace two different LIS implementations
* Run the provided tests and verify that both algorithms return the same LIS length
* Measure how the runtime changes as the input size grows
* Explain why two correct algorithms for the same problem can behave so differently

---

## ✅ Task 1: Read the Code and Run the Tests

Open the following files:

* `algorithms.h`
* `algorithms.cc`
* `test.cc`

Your job today is **not** to implement LIS from scratch. Instead, you should:

* read both LIS implementations
* identify what each one is computing
* understand why both return the same answer
* run the tests and verify that the code behaves as expected

### What to look for

As you read the code, make sure you understand:

* what the quadratic DP solution stores and updates
* how the faster solution uses binary search
* why both algorithms are solving the same problem
* why the faster solution is expected to scale better on larger inputs

### Compile and run the logic test

```bash
g++ -std=c++17 algorithms.cc test.cc -o test_runner && ./test_runner
```

---

## ⏱️ Task 2: Run the Measurement Program

Now open `day5.cc`.

This program generates arrays of increasing size and compares the runtime of the two LIS algorithms.

### Primary Measurement

**Runtime**

Your job is to run the measurement program, inspect the output, and explain how the runtime gap changes as the input size increases.

### Compile and run the measurement program

```bash
g++ -std=c++17 algorithms.cc day5.cc -o day5_runner && ./day5_runner
```

---

## 🧠 Reflection Questions

Be prepared to explain the following:

1. Why do both algorithms return the same LIS length?
2. Why does the runtime gap become more visible as the input size grows?
3. Why might the difference seem smaller on very small inputs?
4. What is the main idea that makes the (O(n \log n)) version faster?
5. Why is runtime the right measurement for today’s comparison?

---

## 🏁 Day 5 Sign-Off

To receive sign-off for Day 5, you must show:

* that you ran the provided tests successfully
* that you ran the measurement program successfully
* the runtime results for both LIS implementations on several input sizes
* a short verbal explanation of why the (O(n \log n)) algorithm scales better than the (O(n^2)) dynamic programming algorithm


## 🚀 Day 6 (5/11): DP on Trees

Today’s goal is to study how special structure can turn a hard-looking search problem into a manageable dynamic programming problem.

You are provided with two working implementations for **minimum vertex cover on a tree**:

* a **brute force** algorithm that checks all subsets of vertices
* a **tree-DP** algorithm that uses the recursive structure of a tree

Both algorithms compute the same answer, but they do not scale the same way.

Today, the main focus is to measure how their **runtime** changes as the size of the tree increases.

---

## 🎯 Today’s Goals

* Read and trace two different algorithms for minimum vertex cover on a tree
* Run the provided tests and verify that both algorithms return the same answer
* Measure how the runtime changes as the number of vertices grows
* Explain why tree structure allows dynamic programming to avoid brute-force search

---

## ✅ Task 1: Read the Code and Run the Tests

Open the following files:

* `algorithms.h`
* `algorithms.cc`
* `test.cc`

Your job today is **not** to implement tree DP from scratch. Instead, you should:

* read both minimum-vertex-cover implementations
* understand how brute force checks subsets
* understand how the tree-DP recurrence works
* run the tests and verify that the code behaves as expected

### What to look for

As you read the code, make sure you understand:

* how brute force represents a candidate vertex cover
* why brute force becomes expensive very quickly
* what the two DP states mean for each node
* why the tree-DP solution only needs to process local subtree information
* why the two algorithms still produce the same final answer

### Compile and run the logic test

```bash
g++ -std=c++17 algorithms.cc test.cc -o test_runner && ./test_runner
```

---

## ⏱️ Task 2: Run the Measurement Program

Now open `day6.cc`.

This program compares brute force and tree DP on trees of increasing size. It reports the runtime of both approaches on:

* path-shaped trees
* binary-shaped trees

### Primary Measurement

**Runtime**

Your job is to run the measurement program, inspect the output, and explain how the runtime gap changes as the tree size increases.

### Compile and run the measurement program

```bash
g++ -std=c++17 algorithms.cc day6.cc -o day6_runner && ./day6_runner
```

---

## 🧠 Reflection Questions

Be prepared to explain the following:

1. Why does brute force become impractical so quickly as the number of vertices grows?
2. Why does the tree-DP approach remain manageable?
3. What do the “include this node” and “exclude this node” states mean?
4. Why is tree structure what makes this dynamic programming approach possible?
5. Why is runtime the right measurement for today’s comparison?

---

## 🏁 Day 6 Sign-Off

To receive sign-off for Day 6, you must show:

* that you ran the provided tests successfully
* that you ran the measurement program successfully
* the runtime results for brute force and tree DP on several tree sizes
* a short verbal explanation of why tree DP scales better than brute force
