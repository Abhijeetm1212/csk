#include <stdio.h>
#include <cuda.h>

// CUDA Kernel for Vector Addition
__global__ void vectorAdd(int *A, int *B, int *C, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < n)
    {
        C[i] = A[i] + B[i];
    }
}

int main()
{
    int n;

    // Take size input from user
    printf("Enter size of vectors: ");
    scanf("%d", &n);

    int size = n * sizeof(int);

    // Host arrays
    int h_A[n], h_B[n], h_C[n];

    // Device arrays
    int *d_A, *d_B, *d_C;

    // Input vector A
    printf("Enter elements of Vector A:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &h_A[i]);
    }

    // Input vector B
    printf("Enter elements of Vector B:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &h_B[i]);
    }

    // Allocate memory on GPU
    cudaMalloc((void **)&d_A, size);
    cudaMalloc((void **)&d_B, size);
    cudaMalloc((void **)&d_C, size);

    // Copy data from CPU to GPU
    cudaMemcpy(d_A, h_A, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, h_B, size, cudaMemcpyHostToDevice);

    // Kernel launch
    int threads = 256;
    int blocks = (n + threads - 1) / threads;

    vectorAdd<<<blocks, threads>>>(d_A, d_B, d_C, n);

    // Copy result back to CPU
    cudaMemcpy(h_C, d_C, size, cudaMemcpyDeviceToHost);

    // Print result
    printf("\nResultant Vector:\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", h_C[i]);
    }

    // Free GPU memory
    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}







































































































































































































































































































































/*


# CUDA in Very Simple Language

CUDA is a way to use the computer’s **GPU** for calculations.

Normally:

* CPU works slowly but smartly
* GPU works very fast on many tasks together

---

# Easy Understanding

## CPU Example

Suppose you have to add:

```text id="mpjlwm"
1+5
2+4
3+3
4+2
5+1
```

CPU does:

```text id="m9gc9f"
First addition
Then second
Then third
...
```

One by one.

---

# GPU Example

GPU does:

```text id="j8h7ng"
All additions together
```

So it becomes much faster.

---

# What is CUDA Program Doing?

The program:

1. Takes input from user
2. Sends data to GPU
3. GPU calculates answer
4. Returns result
5. Prints output

---

# Vector Addition in Easy Way

Suppose:

Vector A:

```text id="ttz47p"
1 2 3 4
```

Vector B:

```text id="k2t9a7"
5 6 7 8
```

Addition:

```text id="6g6q0k"
1+5 = 6
2+6 = 8
3+7 = 10
4+8 = 12
```

Result:

```text id="6k8vdw"
6 8 10 12
```

---

# How GPU Works Here

GPU creates many workers called **threads**.

Each thread does one addition.

Example:

| Thread   | Work  |
| -------- | ----- |
| Thread 1 | 1 + 5 |
| Thread 2 | 2 + 6 |
| Thread 3 | 3 + 7 |
| Thread 4 | 4 + 8 |

All work together.

This is called:

# Parallel Processing

---

# Important Lines in Program

## 1. Kernel Function

```cpp id="krr8fj"
__global__ void vectorAdd(...)
```

Means:

```text id="jg3s6m"
This function runs on GPU
```

---

# 2. Thread Number

```cpp id="r8wrgt"
threadIdx.x
```

Means:

```text id="j0m46x"
Which thread is working now
```

---

# 3. Calculate Position

```cpp id="x5z9yb"
int i = blockIdx.x * blockDim.x + threadIdx.x;
```

Means:

```text id="x62m3i"
Find which element this thread should process
```

Example:

* Thread 0 ? first element
* Thread 1 ? second element
* Thread 2 ? third element

---

# 4. Actual Addition

```cpp id="o0i4gx"
C[i] = A[i] + B[i];
```

Means:

```text id="23u8n6"
Add elements and store answer
```

---

# Memory Flow

```text id="u4pj8q"
CPU Memory  ?  GPU Memory
GPU calculates
GPU Memory  ?  CPU Memory
```

---

# Matrix Multiplication Simple Idea

Matrix A:

```text id="lzljq3"
1 2
3 4
```

Matrix B:

```text id="y0h8a5"
5 6
7 8
```

GPU calculates each position separately.

Example:

First element:

```text id="v1m1yd"
(1×5) + (2×7)
= 5 + 14
= 19
```

Second element:

```text id="3n0a0m"
(1×6) + (2×8)
= 6 + 16
= 22
```

Result:

```text id="m7zrr9"
19 22
43 50
```

---

# How GPU Helps in Matrix Multiplication

Each thread calculates one matrix element.

Example:

| Thread   | Work              |
| -------- | ----------------- |
| Thread 1 | Calculate C[0][0] |
| Thread 2 | Calculate C[0][1] |
| Thread 3 | Calculate C[1][0] |
| Thread 4 | Calculate C[1][1] |

All together.

Very fast.

---

# Real Life Example

## CPU

One student solving 100 sums alone.

## GPU

100 students solving 1 sum each.

GPU finishes earlier.

---

# Final Simple Summary

| Term                  | Simple Meaning          |
| --------------------- | ----------------------- |
| CUDA                  | Use GPU for programming |
| GPU                   | Very fast processor     |
| Thread                | One worker              |
| Kernel                | Function running on GPU |
| Parallel              | Many tasks together     |
| Vector Addition       | Add array elements      |
| Matrix Multiplication | Multiply matrices       |






```cpp
#include <stdio.h>      // For input and output
#include <cuda.h>       // For CUDA functions

// GPU function for vector addition
__global__ void vectorAdd(int *A, int *B, int *C, int n)
{
    // Find index number for each thread
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    // Check index is inside vector size
    if (i < n)
    {
        // Add vector elements
        C[i] = A[i] + B[i];
    }
}

int main()
{
    int n;

    // Take vector size from user
    printf("Enter size of vectors: ");
    scanf("%d", &n);

    // Calculate memory size
    int size = n * sizeof(int);

    // Arrays in CPU memory
    int h_A[n], h_B[n], h_C[n];

    // Pointers for GPU memory
    int *d_A, *d_B, *d_C;

    // Input first vector
    printf("Enter elements of Vector A:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &h_A[i]);
    }

    // Input second vector
    printf("Enter elements of Vector B:\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &h_B[i]);
    }

    // Allocate memory on GPU for Vector A
    cudaMalloc((void **)&d_A, size);

    // Allocate memory on GPU for Vector B
    cudaMalloc((void **)&d_B, size);

    // Allocate memory on GPU for Result Vector
    cudaMalloc((void **)&d_C, size);

    // Copy Vector A from CPU to GPU
    cudaMemcpy(d_A, h_A, size, cudaMemcpyHostToDevice);

    // Copy Vector B from CPU to GPU
    cudaMemcpy(d_B, h_B, size, cudaMemcpyHostToDevice);

    // Number of threads in one block
    int threads = 256;

    // Calculate number of blocks needed
    int blocks = (n + threads - 1) / threads;

    // Call GPU function
    vectorAdd<<<blocks, threads>>>(d_A, d_B, d_C, n);

    // Copy result from GPU to CPU
    cudaMemcpy(h_C, d_C, size, cudaMemcpyDeviceToHost);

    // Print final vector
    printf("\nResultant Vector:\n");

    for (int i = 0; i < n; i++)
    {
        printf("%d ", h_C[i]);
    }

    // Free GPU memory
    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}
```






Sample Input

Enter size of vectors: 5

Enter elements of Vector A:
1 2 3 4 5

Enter elements of Vector B:
5 4 3 2 1


Resultant Vector:
6 6 6 6 6

















*/






















