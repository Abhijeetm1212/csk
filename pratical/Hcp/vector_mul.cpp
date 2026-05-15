#include <stdio.h>
#include <cuda.h>

#define MAX 10

// CUDA Kernel for Matrix Multiplication
__global__ void matrixMul(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int n)
{
    int row = threadIdx.y;
    int col = threadIdx.x;

    int sum = 0;

    if (row < n && col < n)
    {
        for (int k = 0; k < n; k++)
        {
            sum += A[row][k] * B[k][col];
        }

        C[row][col] = sum;
    }
}

int main()
{
    int n;

    printf("Enter order of matrix: ");
    scanf("%d", &n);

    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

    int (*d_A)[MAX], (*d_B)[MAX], (*d_C)[MAX];

    // Input Matrix A
    printf("Enter elements of Matrix A:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &A[i][j]);
        }
    }

    // Input Matrix B
    printf("Enter elements of Matrix B:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &B[i][j]);
        }
    }

    // Allocate memory on GPU
    cudaMalloc((void **)&d_A, sizeof(A));
    cudaMalloc((void **)&d_B, sizeof(B));
    cudaMalloc((void **)&d_C, sizeof(C));

    // Copy matrices from CPU to GPU
    cudaMemcpy(d_A, A, sizeof(A), cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B, sizeof(B), cudaMemcpyHostToDevice);

    // Define block size
    dim3 threads(n, n);

    // Kernel launch
    matrixMul<<<1, threads>>>(d_A, d_B, d_C, n);

    // Copy result back to CPU
    cudaMemcpy(C, d_C, sizeof(C), cudaMemcpyDeviceToHost);

    // Print result matrix
    printf("\nResultant Matrix:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    // Free GPU memory
    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}
































































































/*

# Matrix Multiplication using CUDA — Very Simple Explanation

Matrix multiplication means:

* Rows of first matrix are multiplied with columns of second matrix.

CUDA uses GPU to do many calculations together.

---

# Example

Matrix A:

```text id="m2qknl"
1 2
3 4
```

Matrix B:

```text id="y9cn9g"
5 6
7 8
```

We want Result Matrix C.

---

# How Multiplication Happens

## First Element

Position:

```text id="l1lz0z"
C[0][0]
```

Calculation:

```text id="t9a5ya"
(1×5) + (2×7)
= 5 + 14
= 19
```

---

## Second Element

Position:

```text id="gvfxtt"
C[0][1]
```

Calculation:

```text id="6m3ygr"
(1×6) + (2×8)
= 6 + 16
= 22
```

---

## Third Element

Position:

```text id="wq7v7d"
C[1][0]
```

Calculation:

```text id="mn5e4v"
(3×5) + (4×7)
= 15 + 28
= 43
```

---

## Fourth Element

Position:

```text id="u0v1s8"
C[1][1]
```

Calculation:

```text id="tq4jqm"
(3×6) + (4×8)
= 18 + 32
= 50
```

---

# Final Answer

```text id="vty6al"
19 22
43 50
```

---

# How CUDA Makes It Fast

Normally CPU calculates:

```text id="k6zhva"
One element at a time
```

But GPU calculates:

```text id="z1h34u"
Many elements together
```

---

# GPU Threads Working

| Thread   | Work              |
| -------- | ----------------- |
| Thread 1 | Calculate C[0][0] |
| Thread 2 | Calculate C[0][1] |
| Thread 3 | Calculate C[1][0] |
| Thread 4 | Calculate C[1][1] |

All threads work at the same time.

This is called:

# Parallel Processing

---

# Important CUDA Concepts

## 1. Kernel Function

```cpp id="5wcvk8"
__global__ void matrixMul(...)
```

Means:

```text id="2ewg92"
This function runs on GPU
```

---

# 2. Row and Column

```cpp id="m3f6hl"
int row = threadIdx.y;
int col = threadIdx.x;
```

Means:

```text id="u11rzv"
Find which matrix position this thread will calculate
```

Example:

* row = 0
* col = 1

Then thread calculates:

```text id="h9n0gm"
C[0][1]
```

---

# 3. Multiplication Loop

```cpp id="z1b7a4"
for(int k=0; k<n; k++)
```

Means:

```text id="o1dxwz"
Multiply row elements with column elements one by one
```

---

# 4. Main Formula

```cpp id="j7y7tw"
sum += A[row][k] * B[k][col];
```

Means:

```text id="t0rkqs"
Multiply and add values
```

---

# 5. Store Result

```cpp id="z3c0dr"
C[row][col] = sum;
```

Means:

```text id="k6rq75"
Save final answer in result matrix
```

---

# Full Working Flow

```text id="t8p8m7"
1. User enters matrices
2. CPU sends matrices to GPU
3. GPU creates many threads
4. Each thread calculates one matrix element
5. GPU sends result back
6. Output is printed
```

---

# Memory Flow

```text id="zprvx4"
CPU Memory
     ?
GPU Memory
     ?
GPU Calculation
     ?
CPU Memory
```

---

# Real Life Example

Suppose a classroom has:

* 1000 calculations

## CPU

One student solves all 1000 sums.

Slow.

## GPU

1000 students solve 1 sum each.

Very fast.

---

# Final Simple Summary

| Term     | Simple Meaning             |
| -------- | -------------------------- |
| Matrix   | Table of numbers           |
| Thread   | One GPU worker             |
| Kernel   | Function running on GPU    |
| Row      | Horizontal line            |
| Column   | Vertical line              |
| Parallel | Many tasks together        |
| CUDA     | GPU programming technology |





```cpp id="3fh6qu"
#include <stdio.h>      // For input and output
#include <cuda.h>       // For CUDA functions

#define MAX 10          // Maximum matrix size

// GPU function for matrix multiplication
__global__ void matrixMul(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int n)
{
    // Get row number
    int row = threadIdx.y;

    // Get column number
    int col = threadIdx.x;

    // Variable to store sum
    int sum = 0;

    // Check row and column are inside matrix size
    if (row < n && col < n)
    {
        // Multiply row and column elements
        for (int k = 0; k < n; k++)
        {
            sum += A[row][k] * B[k][col];
        }

        // Store final result in matrix C
        C[row][col] = sum;
    }
}

int main()
{
    int n;

    // Take matrix size from user
    printf("Enter order of matrix: ");
    scanf("%d", &n);

    // Matrices in CPU memory
    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

    // Pointers for GPU memory
    int (*d_A)[MAX], (*d_B)[MAX], (*d_C)[MAX];

    // Input Matrix A
    printf("Enter elements of Matrix A:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &A[i][j]);
        }
    }

    // Input Matrix B
    printf("Enter elements of Matrix B:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &B[i][j]);
        }
    }

    // Allocate memory on GPU for Matrix A
    cudaMalloc((void **)&d_A, sizeof(A));

    // Allocate memory on GPU for Matrix B
    cudaMalloc((void **)&d_B, sizeof(B));

    // Allocate memory on GPU for Result Matrix
    cudaMalloc((void **)&d_C, sizeof(C));

    // Copy Matrix A from CPU to GPU
    cudaMemcpy(d_A, A, sizeof(A), cudaMemcpyHostToDevice);

    // Copy Matrix B from CPU to GPU
    cudaMemcpy(d_B, B, sizeof(B), cudaMemcpyHostToDevice);

    // Create threads according to matrix size
    dim3 threads(n, n);

    // Call GPU function
    matrixMul<<<1, threads>>>(d_A, d_B, d_C, n);

    // Copy result from GPU to CPU
    cudaMemcpy(C, d_C, sizeof(C), cudaMemcpyDeviceToHost);

    // Print result matrix
    printf("\nResultant Matrix:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", C[i][j]);
        }

        printf("\n");
    }

    // Free GPU memory
    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}
```



























Sample Input
Enter order of matrix: 2

Enter elements of Matrix A:
1 2
3 4

Enter elements of Matrix B:
5 6
7 8
Sample Output
Resultant Matrix:
19 22
43 50













*/
