#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter elements:\n";

    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int minVal = arr[0];
    int maxVal = arr[0];
    int sum = 0;

    #pragma omp parallel for reduction(+:sum)
    for(int i = 0; i < n; i++) {
        sum += arr[i];
    }

    #pragma omp parallel for reduction(min:minVal)
    for(int i = 0; i < n; i++) {
        if(arr[i] < minVal) {
            minVal = arr[i];
        }
    }

    #pragma omp parallel for reduction(max:maxVal)
    for(int i = 0; i < n; i++) {
        if(arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }

    double average = (double)sum / n;

    cout << "\nSum = " << sum << endl;
    cout << "Minimum = " << minVal << endl;
    cout << "Maximum = " << maxVal << endl;
    cout << "Average = " << average << endl;

    return 0;
}











































































































































































































































































































































































































































































































































































































/*



// Header file for input and output
#include <iostream>

// Header file for using vector
#include <vector>

// Header file for OpenMP parallel programming
#include <omp.h>

// Use standard namespace
using namespace std;

// Main function starts
int main() {

    // Variable to store size of array
    int n;

    // Ask user to enter number of elements
    cout << "Enter number of elements: ";

    // Take input from user
    cin >> n;

    // Create vector array of size n
    vector<int> arr(n);

    // Ask user to enter array elements
    cout << "Enter elements:\n";

    // Loop to take array input
    for(int i = 0; i < n; i++) {

        // Store elements in array
        cin >> arr[i];
    }

    // Initialize minimum value with first element
    int minVal = arr[0];

    // Initialize maximum value with first element
    int maxVal = arr[0];

    // Initialize sum as 0
    int sum = 0;

    // Parallel loop for sum operation
    #pragma omp parallel for reduction(+:sum)

    // Loop through all array elements
    for(int i = 0; i < n; i++) {

        // Add elements to sum
        sum += arr[i];
    }

    // Parallel loop for minimum operation
    #pragma omp parallel for reduction(min:minVal)

    // Loop through all elements
    for(int i = 0; i < n; i++) {

        // Check if current element is smaller
        if(arr[i] < minVal) {

            // Update minimum value
            minVal = arr[i];
        }
    }

    // Parallel loop for maximum operation
    #pragma omp parallel for reduction(max:maxVal)

    // Loop through all elements
    for(int i = 0; i < n; i++) {

        // Check if current element is bigger
        if(arr[i] > maxVal) {

            // Update maximum value
            maxVal = arr[i];
        }
    }

    // Calculate average
    double average = (double)sum / n;

    // Print sum
    cout << "\nSum = " << sum << endl;

    // Print minimum value
    cout << "Minimum = " << minVal << endl;

    // Print maximum value
    cout << "Maximum = " << maxVal << endl;

    // Print average value
    cout << "Average = " << average << endl;

    // End program successfully
    return 0;
}




























How This Program Works (Easy Language)
1. Input Array

User enters numbers into the array.

Example:

10 20 30 40 50
2. Parallel Reduction

OpenMP divides work among multiple CPU threads.

Each thread works on part of the array at the same time.

This makes execution faster.

3. Sum Operation
#pragma omp parallel for reduction(+:sum)
+ means add values together.
Each thread calculates partial sum.
OpenMP combines all partial sums into final answer.

Example:

Thread 1 ? 10 + 20 = 30
Thread 2 ? 30 + 40 = 70
Thread 3 ? 50

Final Sum = 30 + 70 + 50 = 150
4. Minimum Operation
reduction(min:minVal)
Finds smallest value using parallel threads.

Result:

Minimum = 10
5. Maximum Operation
reduction(max:maxVal)
Finds largest value using parallel threads.

Result:

Maximum = 50
6. Average
average = sum / n

Example:

150 / 5 = 30



































*/
