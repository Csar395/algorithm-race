#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


/**
 * @brief ShellSort algorithm.
 * An optimization of insertion sort that allows the exchange of items that are far apart.
 * The interval between elements is gradually decreased to one.
 *
 * @complexity
 * Time: Depends on the gap sequence. O(n^2) in worst case, but can be better.
 * Space: O(1) (in-place).
 */
void shellSort(int array[], int length) {
    int gap = length / 2;
    while (gap > 0) {
        for (int i = gap; i < length; i++) {
            int temp = array[i];
            int j = i;
            while (j >= gap && array[j - gap] > temp) {
                array[j] = array[j - gap];
                j = j - gap;
            }
            array[j] = temp;
        }
        gap /= 2;
    }
}

void shellSortWrapper(int array[], int start, int end) {
    shellSort(array + start, end - start + 1);
}

/**
 * @brief Heapsort algorithm.
 * Builds a max-heap from the array, then repeatedly extracts the maximum element
 * from the heap and moves it to the sorted portion of the array.
 *
 * @complexity
 * Time: O(n log n) for all cases.
 * Space: O(1) (in-place).
 */
void heapify(int array[], int heapSize, int currentIndex) {
    int largest = currentIndex;
    int left = 2*currentIndex + 1;
    int right = 2*currentIndex + 2;

    if (left < heapSize && array[left] > array[largest]) {
        largest = left;
    }
    if (right < heapSize && array[right] > array[largest]) {
        largest = right;
    }

    if (largest != currentIndex) {
        int temp = array[currentIndex];
        array[currentIndex] = array[largest];
        array[largest] = temp;
        heapify(array, heapSize, largest);
    }
}

void heapsort(int array[], int heapSize) {
    for (int i = heapSize/2 - 1; i >= 0; i--) {
        heapify(array, heapSize, i);
    }

    for (int i = heapSize - 1; i > 0; i--) {
        int temp = array[0];
        array[0] = array[i];
        array[i] = temp;
        heapify(array, i, 0);
    }
}

void heapsortWrapper(int array[], int start, int end) {
    int length = end - start + 1;
    heapsort(array + start, length);
}

/**
 * @brief Insertion Sort algorithm.
 * Iterates through the input elements and inserts each element into its
 * correct position in the sorted part of the array.
 *
 * @complexity
 * Time: O(n^2) in average and worst case. O(n) in best case (already sorted).
 * Space: O(1) (in-place).
 */
void insertionSort(int array[], int length) {
    for (int current = 1; current < length; current++) {
        int keyValue = array[current];
        int position = current - 1;

        while(position >= 0 && array[position] > keyValue) {
            array[position + 1] = array[position];
            position--;
        }
        array[position + 1] = keyValue;
    }
}

void insertionSortWrapper(int array[], int start, int end) {
    insertionSort(array + start, end - start + 1);
}

/**
 * @brief Merge Sort algorithm (Divide & Conquer).
 * Recursively divides the array into two halves, sorts them, and then merges them back together.
 *
 * @complexity
 * Time: O(n log n) for all cases.
 * Space: O(n) auxiliary space.
 */
void merge(int array[], int p, int q, int r) {

    int n1 = q - p + 1;
    int n2 = r - q;
    int leftArray[n1 + 1];
    int rightArray[n2 + 1];
    for (int i = 0; i < n1; i++) {
        leftArray[i] = array[p + i];
    }
    for (int j = 0; j < n2; j++) {
        rightArray[j] = array[q + 1 + j];
    }
    leftArray[n1] = INT_MAX;
    rightArray[n2] = INT_MAX;

    int i = 0, j = 0;
    for (int k = p; k <= r; k++) {
        if (leftArray[i] <= rightArray[j]) {
            array[k] = leftArray[i];
            i++;
        } else {
            array[k] = rightArray[j];
            j++;
        }
    }
}

void mergeSort(int A[], int p, int r) {
    if(p < r) {
        int q = ((p+r)/2);
        mergeSort(A, p, q);
        mergeSort(A, q + 1, r);
        merge(A, p, q, r);
    }
}

/**
 * @brief QuickSort algorithm and its variants (Divide & Conquer).
 * Picks an element as a pivot and partitions the given array around the picked pivot.
 * Variations implement different pivot selection strategies:
 * - quickSort:           Uses the last element as the pivot.
 * - randomizedQuickSort: Uses a random element as the pivot.
 * - medianQuicksort:     Uses the median of the first, middle, and last elements as the pivot.
 *
 * @complexity
 * Time: O(n log n) on average. O(n^2) in the worst case (e.g., for standard quickSort with sorted data).
 *       Randomized and Median-of-Three variants make the worst-case less likely.
 * Space: O(log n) for recursion stack (in-place partitioning).
 */
// Partition function (used by all quickSort variants)
int partition(int array[], int start, int end) {
    int pivotValue = array[end];
    int smallerIndex = start - 1;

    for (int currentIndex = start; currentIndex <= end - 1; currentIndex++) {
        if (array[currentIndex] <= pivotValue) {
            smallerIndex++;
            int temp = array[smallerIndex];
            array[smallerIndex] = array[currentIndex];
            array[currentIndex] = temp;
        }
    }

    int temp = array[smallerIndex + 1];
    array[smallerIndex + 1] = array[end];
    array[end] = temp;

    return smallerIndex + 1;
}

// Standard QuickSort (last element as pivot)
void quickSort(int array[], int start, int end) {
    if (start < end) {
        int pivotIndex = partition(array, start, end);
        quickSort(array, start, pivotIndex - 1);
        quickSort(array, pivotIndex + 1, end);
    }
}

// Randomized partition function
int randomizedPartition(int array[], int start, int end) {
    int randomPivotIndex = start + rand() % (end - start + 1);

    int temp = array[randomPivotIndex];
    array[randomPivotIndex] = array[end];
    array[end] = temp;

    return partition(array, start, end);
}

// Randomized QuickSort
void randomizedQuickSort(int array[], int start, int end) {
    if (start < end) {
        int pivotIndex = randomizedPartition(array, start, end);
        randomizedQuickSort(array, start, pivotIndex - 1);
        randomizedQuickSort(array, pivotIndex + 1, end);
    }
}

int medianOfThree(int array[], int start, int mid, int end) {
    int a = array[start];
    int b = array[mid];
    int c = array[end];

    if ((a <= b && b <= c) || (c <= b && b <= a))
        return mid;
    if ((b <= a && a <= c) || (c <= a && a <= b))
        return start;
    return end;
}

int medianPartition(int array[], int start, int end) {
    int m = medianOfThree(array, start, (start + end)/2, end);
    int temp = array[m];
    array[m] = array[end];
    array[end] = temp;
    return partition(array, start, end);
}

void medianQuicksort(int array[],int start,int end) {
    if(start < end) {
        int medianindex = medianPartition(array, start, end);
        medianQuicksort(array, start, medianindex - 1);
        medianQuicksort(array, medianindex + 1, end);
    }
}

/**
 * @brief Reads integers from a text file into a dynamically allocated array.
 *
 * @param filename The name of the input file.
 * @param array A pointer to an integer pointer where the read array will be stored.
 * @return The number of integers read, or -1 on error.
 * @note The caller is responsible for freeing the allocated memory for the array.
 */
int readArrayFromFile(const char *filename, int **array) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("--- Error opening the file!\n");
        return -1;
    }

    int capacity = 1000;  // Initial capacity
    int *arr = malloc(capacity * sizeof(int));
    if (!arr) {
        printf("--- Memory allocation error!\n");
        fclose(fp);
        return -1;
    }

    int n = 0;
    while (fscanf(fp, "%d", &arr[n]) == 1) {
        n++;
        // If the array is full, double its capacity
        if (n >= capacity) {
            capacity *= 2;
            arr = realloc(arr, capacity * sizeof(int));
            if (!arr) {
                printf("--- Memory reallocation error!\n");
                fclose(fp);
                return -1;
            }
        }
    }

    fclose(fp);

    *array = arr;
    return n;
}

/**
 * @brief Writes an integer array to a text file, with each element on a new line.
 *
 * @param filename The name of the target file. The file will be overwritten if it exists.
 * @param array The integer array to be written.
 * @param n The number of elements in the array.
 */
void writeArrayInFile(const char *filename, int array[], int n) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Error opening file: %s\n", filename);
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d\n", array[i]);
    }
    fclose(f);
}

/**
 * @brief Generates a text file containing n unique, randomly shuffled numbers.
 * Uses the Fisher-Yates shuffle algorithm to randomize the order.
 *
 * @param filename The name of the file to be created.
 * @param n The number of random numbers to generate.
 */
void generateRandomListFile(const char *filename, int n) {
    FILE *f = fopen(filename, "w");

    if (!f) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    int *array = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        array[i] = i + 1;
    }

    srand(time(NULL));
    for(int i = n - 1; i > 0; i--) {
        int j = rand() % (i+1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }

    for (int i = 0; i < n; i++) {
        fprintf(f, "%d\n", array[i]);
    }
    fclose(f);

    free(array);
}

double measureTime(void (sortFunc)(int*, int, int), int *array, int n, int runs) {
    int *copy = malloc(n * sizeof(int));
    if (!copy) return -1;

    double totalTime = 0;

    for (int i = 0; i < runs; i++) {
        memcpy(copy, array, n * sizeof(int));
        clock_t start = clock();
        sortFunc(copy, 0, n-1);
        clock_t end = clock();
        totalTime += (double)(end-start)/CLOCKS_PER_SEC;
    }

    free(copy);
    return totalTime / runs;
}

/**
 * @brief Main function to benchmark various sorting algorithms.
 *
 * This program generates a file with random numbers, reads them, and then
 * measures the execution time of several sorting algorithms:
 * - QuickSort (standard, randomized, median-of-three)
 * - MergeSort
 * - InsertionSort
 * - HeapSort
 * - ShellSort
 *
 * The results, including runtimes and complexities, are printed in a table.
 */
int main(void) {
    int *array = NULL;
    generateRandomListFile("zahlen.txt", 100000);
    int n = readArrayFromFile("zahlen.txt", &array);

    if (n < 0) {
        printf("--- Error reading the file!\n");
        return 1;
    }

    printf("\n+++ Algorithm Comparison +++\n");

    double timeTakenQS = measureTime(quickSort, array, n, 5);
    double timeTakenRQS = measureTime(randomizedQuickSort, array, n, 5);
    double timeTakenMQS = measureTime(medianQuicksort, array, n, 5);
    double timeTakenMS = measureTime(mergeSort, array, n, 5);
    double timeTakenIS = measureTime(insertionSortWrapper, array, n, 5);
    double timeTakenHS = measureTime(heapsortWrapper, array, n, 5);
    double timeTakenSS = measureTime(shellSortWrapper, array, n, 5);

    double times[] = {timeTakenQS, timeTakenRQS, timeTakenMQS, timeTakenMS, timeTakenIS, timeTakenHS, timeTakenSS};
    const char *names[] = {"QuickSort", "Randomized QuickSort", "Median QuickSort", "MergeSort", "InsertionSort", "HeapSort", "ShellSort"};
    const char *complexities[] = {"O(n log n)", "O(n log n)", "O(n log n)", "O(n log n)", "O(n^2)", "O(n log n)", "O(n^2)"};
    int numAlgorithms = sizeof(times)/sizeof(times[0]);

    int numAlgos = 7;
    for (int i = 1; i < numAlgos; i++) {
        double keyTime = times[i];
        const char* keyName = names[i];
        const char* keyComplexity = complexities[i];
        int position = i - 1;

        while (position >= 0 && times[position] > keyTime) {
            times[position + 1] = times[position];
            names[position + 1] = names[position];
            complexities[position + 1] = complexities[position];
            position--;
        }

        times[position + 1] = keyTime;
        names[position + 1] = keyName;
        complexities[position + 1] = keyComplexity;
    }

    int fastestIndex = 0;
    for (int i = 1; i < numAlgorithms; i++) {
        if (times[i] < times[fastestIndex]) {
            fastestIndex = i;
        }
    }
    const char* winner = names[fastestIndex];

    printf("%-25s %-20s %-15s\n", "Algorithm", "Runtime (seconds)", "Complexity");
    printf("------------------------------------------------------------\n");
    for(int i = 0; i < numAlgorithms; i++) {
        printf("%-25s %-20f %-15s\n", names[i], times[i], complexities[i]);
    }
    printf("------------------------------------------------------------\n");
    printf("Fastest algorithm: %s\n", winner);

    free(array);
    return 0;
}
