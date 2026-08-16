# DSA Assignment – Searching, Sorting, Arrays & Sparse Matrices

This repository contains C++ solutions for the following Data Structures and Algorithms problems:

1. Binary Search
2. Bubble Sort
3. Missing Number in a Sorted Array
   - Linear-time approach
   - Binary-search approach
4. String Programs
   - Concatenation
   - Reverse
   - Remove vowels
   - Alphabetical sorting
   - Uppercase to lowercase
5. Space-efficient storage of special matrices
   - Diagonal
   - Tri-diagonal
   - Lower triangular
   - Upper triangular
   - Symmetric
6. Sparse Matrix using Triplet Representation
   - Transpose
   - Addition
   - Multiplication
7. Count inversions in an array
8. Count distinct elements in an array

## Compile and Run

Use a C++ compiler such as `g++`.

Example:

```bash
g++ 01_binary_search.cpp -o binary_search
./binary_search
```

For any other file:

```bash
g++ 02_bubble_sort.cpp -o bubble_sort
./bubble_sort
```

## Push to GitHub

From inside this folder:

```bash
git init
git add .
git commit -m "Add DSA assignment solutions"
git branch -M main
git remote add origin YOUR_GITHUB_REPOSITORY_URL
git push -u origin main
```

Replace `YOUR_GITHUB_REPOSITORY_URL` with the URL of the GitHub repository you created.

## Complexity Summary

| Problem | Complexity |
|---|---|
| Binary Search | O(log n) |
| Bubble Sort | O(n²) worst/average |
| Missing Number – Linear | O(n) |
| Missing Number – Binary Search | O(log n) |
| String operations | O(n) to O(n log n), depending on operation |
| Special Matrix Storage | O(n²) reduced to O(n) storage |
| Sparse Matrix Transpose | O(rows × non-zero terms) for simple transpose |
| Sparse Matrix Addition | O(non-zero terms) with sorted triplets |
| Sparse Matrix Multiplication | Depends on number of non-zero terms |
| Count Inversions | O(n log n) |
| Count Distinct Elements | O(n) average |
