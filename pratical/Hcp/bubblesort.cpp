#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

void bubbleSortSequential(vector<int>& arr)
{
    int n = arr.size();

    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void bubbleSortParallel(vector<int>& arr)
{
    int n = arr.size();

    for(int i = 0; i < n; i++)
    {
        if(i % 2 == 0)
        {
            #pragma omp parallel for
            for(int j = 0; j < n - 1; j += 2)
            {
                if(arr[j] > arr[j + 1])
                {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
        else
        {
            #pragma omp parallel for
            for(int j = 1; j < n - 1; j += 2)
            {
                if(arr[j] > arr[j + 1])
                {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }
}

void merge(vector<int>& arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);

    for(int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for(int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while(i < n1 && j < n2)
    {
        if(L[i] <= R[j])
        {
            arr[k++] = L[i++];
        }
        else
        {
            arr[k++] = R[j++];
        }
    }

    while(i < n1)
    {
        arr[k++] = L[i++];
    }

    while(j < n2)
    {
        arr[k++] = R[j++];
    }
}

void mergeSortSequential(vector<int>& arr, int left, int right)
{
    if(left < right)
    {
        int mid = (left + right) / 2;

        mergeSortSequential(arr, left, mid);
        mergeSortSequential(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

void mergeSortParallel(vector<int>& arr, int left, int right)
{
    if(left < right)
    {
        int mid = (left + right) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            mergeSortParallel(arr, left, mid);

            #pragma omp section
            mergeSortParallel(arr, mid + 1, right);
        }

        merge(arr, left, mid, right);
    }
}

void printArray(vector<int>& arr)
{
    for(int i = 0; i < arr.size(); i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> data(n);

    cout << "Enter elements: ";

    for(int i = 0; i < n; i++)
    {
        cin >> data[i];
    }

    vector<int> bubbleSeq = data;
    vector<int> bubblePar = data;
    vector<int> mergeSeq = data;
    vector<int> mergePar = data;

    double start, end;

    start = omp_get_wtime();
    bubbleSortSequential(bubbleSeq);
    end = omp_get_wtime();

    cout << "\nSequential Bubble Sort: ";
    printArray(bubbleSeq);

    cout << "Time: " << end - start << " seconds" << endl;

    start = omp_get_wtime();
    bubbleSortParallel(bubblePar);
    end = omp_get_wtime();

    cout << "\nParallel Bubble Sort: ";
    printArray(bubblePar);

    cout << "Time: " << end - start << " seconds" << endl;

    start = omp_get_wtime();
    mergeSortSequential(mergeSeq, 0, n - 1);
    end = omp_get_wtime();

    cout << "\nSequential Merge Sort: ";
    printArray(mergeSeq);

    cout << "Time: " << end - start << " seconds" << endl;

    start = omp_get_wtime();
    mergeSortParallel(mergePar, 0, n - 1);
    end = omp_get_wtime();

    cout << "\nParallel Merge Sort: ";
    printArray(mergePar);

    cout << "Time: " << end - start << " seconds" << endl;

    return 0;
}
























































































































































































































































































































































































































































































































































// #include <iostream>     
// Used for input and output like cin and cout

// #include <vector>       
// Used to create dynamic arrays using vector

// #include <omp.h>        
// Needed for OpenMP parallel programming

// using namespace std;    
// So we can write cout instead of std::cout



// void bubbleSortSequential(vector<int>& arr)
// Function for normal Bubble Sort
// vector<int>& arr means original array is passed
// {
//     int n = arr.size();
//     // Finds total number of elements in array

//     for(int i = 0; i < n - 1; i++)
//     // Outer loop runs multiple passes
//     {
//         for(int j = 0; j < n - i - 1; j++)
//         // Inner loop compares adjacent elements
//         {
//             if(arr[j] > arr[j + 1])
//             // If left element is bigger than right
//             {
//                 swap(arr[j], arr[j + 1]);
//                 // Swap the elements
//             }
//         }
//     }
// }



// void bubbleSortParallel(vector<int>& arr)
// Parallel Bubble Sort function
// {
//     int n = arr.size();
//     // Store size of array

//     for(int i = 0; i < n; i++)
//     // Loop for passes
//     {
//         if(i % 2 == 0)
//         // Even phase
//         {
//             #pragma omp parallel for
//             // OpenMP divides loop work among threads

//             for(int j = 0; j < n - 1; j += 2)
//             // Compare pairs like (0,1) (2,3)
//             {
//                 if(arr[j] > arr[j + 1])
//                 {
//                     swap(arr[j], arr[j + 1]);
//                     // Swap if wrong order
//                 }
//             }
//         }

//         else
//         // Odd phase
//         {
//             #pragma omp parallel for
//             // Parallel execution again

//             for(int j = 1; j < n - 1; j += 2)
//             // Compare pairs like (1,2) (3,4)
//             {
//                 if(arr[j] > arr[j + 1])
//                 {
//                     swap(arr[j], arr[j + 1]);
//                 }
//             }
//         }
//     }
// }



// void merge(vector<int>& arr, int left, int mid, int right)
// Function to combine two sorted parts
// {
//     int n1 = mid - left + 1;
//     // Size of left half

//     int n2 = right - mid;
//     // Size of right half

//     vector<int> L(n1), R(n2);
//     // Temporary arrays

//     for(int i = 0; i < n1; i++)
//         L[i] = arr[left + i];
//     // Copy left half

//     for(int j = 0; j < n2; j++)
//         R[j] = arr[mid + 1 + j];
//     // Copy right half

//     int i = 0, j = 0, k = left;
//     // i for left array
//     // j for right array
//     // k for main array

//     while(i < n1 && j < n2)
//     // Compare elements from both halves
//     {
//         if(L[i] <= R[j])
//         {
//             arr[k++] = L[i++];
//             // Put smaller element into original array
//         }
//         else
//         {
//             arr[k++] = R[j++];
//         }
//     }

//     while(i < n1)
//     // Copy remaining left elements
//     {
//         arr[k++] = L[i++];
//     }

//     while(j < n2)
//     // Copy remaining right elements
//     {
//         arr[k++] = R[j++];
//     }
// }



// void mergeSortSequential(vector<int>& arr, int left, int right)
// Normal Merge Sort
// {
//     if(left < right)
//     // Continue only if more than one element
//     {
//         int mid = (left + right) / 2;
//         // Find middle position

//         mergeSortSequential(arr, left, mid);
//         // Sort left half

//         mergeSortSequential(arr, mid + 1, right);
//         // Sort right half

//         merge(arr, left, mid, right);
//         // Merge sorted halves
//     }
// }



// void mergeSortParallel(vector<int>& arr, int left, int right)
// Parallel Merge Sort
// {
//     if(left < right)
//     {
//         int mid = (left + right) / 2;

//         #pragma omp parallel sections
//         // Create parallel sections
//         {
//             #pragma omp section
//             // First thread works here
//             mergeSortParallel(arr, left, mid);

//             #pragma omp section
//             // Second thread works here
//             mergeSortParallel(arr, mid + 1, right);
//         }

//         merge(arr, left, mid, right);
//         // Merge both sorted halves
//     }
// }



// void printArray(vector<int>& arr)
// Function to display array
// {
//     for(int i = 0; i < arr.size(); i++)
//     {
//         cout << arr[i] << " ";
//         // Print each element
//     }

//     cout << endl;
//     // Move to next line
// }



// int main()
// {
//     int n;

//     cout << "Enter number of elements: ";
//     // Ask user for size

//     cin >> n;
//     // Store size

//     vector<int> data(n);
//     // Create vector of size n

//     cout << "Enter elements: ";

//     for(int i = 0; i < n; i++)
//     {
//         cin >> data[i];
//         // Take array elements from user
//     }

//     vector<int> bubbleSeq = data;
//     // Copy for sequential bubble sort

//     vector<int> bubblePar = data;
//     // Copy for parallel bubble sort

//     vector<int> mergeSeq = data;
//     // Copy for sequential merge sort

//     vector<int> mergePar = data;
//     // Copy for parallel merge sort

//     double start, end;
//     // Variables for timing

    

//     start = omp_get_wtime();
//     // Start timer

//     bubbleSortSequential(bubbleSeq);
//     // Run sequential bubble sort

//     end = omp_get_wtime();
//     // Stop timer

//     cout << "\nSequential Bubble Sort: ";
//     printArray(bubbleSeq);
//     // Display sorted array

//     cout << "Time: " << end - start << " seconds" << endl;
//     // Print execution time



//     start = omp_get_wtime();

//     bubbleSortParallel(bubblePar);
//     // Run parallel bubble sort

//     end = omp_get_wtime();

//     cout << "\nParallel Bubble Sort: ";
//     printArray(bubblePar);

//     cout << "Time: " << end - start << " seconds" << endl;



//     start = omp_get_wtime();

//     mergeSortSequential(mergeSeq, 0, n - 1);
//     // Run sequential merge sort

//     end = omp_get_wtime();

//     cout << "\nSequential Merge Sort: ";
//     printArray(mergeSeq);

//     cout << "Time: " << end - start << " seconds" << endl;



//     start = omp_get_wtime();

//     mergeSortParallel(mergePar, 0, n - 1);
//     // Run parallel merge sort

//     end = omp_get_wtime();

//     cout << "\nParallel Merge Sort: ";
//     printArray(mergePar);

//     cout << "Time: " << end - start << " seconds" << endl;



//     return 0;
//     // Program ends successfully
// }



















// What is the Aim of This Program?

// This program compares:
// 1. Sequential Sorting
// 2. Parallel Sorting using OpenMP

// to check which one is faster.


// ------------------------------------------------------------


// What is Sequential Processing?

// Sequential means work happens one by one
// using only one CPU thread.

// Example:
// One person arranging books alone.


// ------------------------------------------------------------


// What is Parallel Processing?

// Parallel means multiple tasks happen together
// using multiple CPU cores/threads.

// Example:
// Many people arranging books together.


// ------------------------------------------------------------


// What is OpenMP?

// OpenMP is a library used for parallel programming in C/C++.

// It helps:
// 1. Divide work among CPU cores
// 2. Run loops simultaneously
// 3. Reduce execution time


// ------------------------------------------------------------


// Bubble Sort Concept

// Bubble Sort compares adjacent elements
// and swaps them if they are in wrong order.


// Example:

// 5 2 4 1

// Compare 5 and 2 -> swap
// 2 5 4 1

// Compare 5 and 4 -> swap
// 2 4 5 1

// Compare 5 and 1 -> swap
// 2 4 1 5

// Largest element moves to the end like a bubble.


// ------------------------------------------------------------


// Sequential Bubble Sort

// In sequential Bubble Sort,
// only one comparison happens at a time.

// So it becomes slow for large arrays.


// ------------------------------------------------------------


// Parallel Bubble Sort

// In parallel Bubble Sort,
// multiple comparisons happen together.

// Example:
// (0,1) and (2,3)
// can be checked simultaneously.


// ------------------------------------------------------------


// Odd-Even Transposition Method

// Parallel Bubble Sort uses odd-even method.

// Even Phase:
// Compare:
// (0,1) (2,3) (4,5)

// Odd Phase:
// Compare:
// (1,2) (3,4) (5,6)

// This prevents thread conflicts.


// ------------------------------------------------------------


// Merge Sort Concept

// Merge Sort uses Divide and Conquer method.

// Steps:
// 1. Divide array into smaller parts
// 2. Sort each part
// 3. Merge them back


// Example:

// 8 3 5 1

// Divide:
// 8 3    5 1

// Again divide:
// 8  3   5  1

// Merge:
// 3 8
// 1 5

// Final Merge:
// 1 3 5 8


// ------------------------------------------------------------


// Sequential Merge Sort

// One thread sorts:
// left half
// then right half

// one after another.


// ------------------------------------------------------------


// Parallel Merge Sort

// One thread sorts left half.
// Another thread sorts right half.

// Both run simultaneously.

// Then merging is done.


// ------------------------------------------------------------


// What Does OpenMP Actually Do?

// #pragma omp parallel for

// Means:
// Divide loop work among multiple threads.


// #pragma omp parallel sections

// Means:
// Run different code sections simultaneously.


// ------------------------------------------------------------


// Performance Measurement

// Program measures time using:

// omp_get_wtime()

// It stores:
// Start Time
// End Time

// Then calculates:

// Total Time = End - Start


// ------------------------------------------------------------


// Why Parallel is Faster?

// Because:
// 1. Multiple CPU cores work together
// 2. Workload gets divided
// 3. Execution time reduces


// ------------------------------------------------------------


// Real Life Example

// Sequential:
// One worker arranges 1000 books alone.

// Parallel:
// 10 workers arrange books together.


// ------------------------------------------------------------


// Final Observation

// Sequential Bubble Sort -> Slow
// Parallel Bubble Sort -> Faster

// Sequential Merge Sort -> Fast
// Parallel Merge Sort -> Fastest


// ------------------------------------------------------------


// Important Viva Points

// Why use OpenMP?
// To perform parallel programming easily in C/C++.


// Why is Parallel Merge Sort faster?
// Because left and right halves are sorted simultaneously.


// Why is Bubble Sort slower?
// Because it repeatedly compares adjacent elements.


// Which algorithm is best here?
// Parallel Merge Sort gives best performance.


//? STEP 1 — Open Compiler Options

//Go to:

//Tools ? Compiler Options
//? STEP 2 — Add OpenMP Flag

//In the box:

//Add the following commands when calling compiler:

//Type:

//-fopenmp

//Click:

//OK
//? STEP 3 — Restart Dev-C++

//lose Dev-C++ completely and open again.













// ---------------- SAMPLE INPUT ----------------

// Enter number of elements: 6

// Enter elements:
// 64 34 25 12 22 11


// ---------------- SAMPLE OUTPUT ----------------

// Sequential Bubble Sort:
// 11 12 22 25 34 64

// Time: 0.00015 seconds


// Parallel Bubble Sort:
// 11 12 22 25 34 64

// Time: 0.00009 seconds


// Sequential Merge Sort:
// 11 12 22 25 34 64

// Time: 0.00004 seconds


// Parallel Merge Sort:
// 11 12 22 25 34 64

// Time: 0.00002 seconds

