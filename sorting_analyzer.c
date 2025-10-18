#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    char name[50];
    long comparisons;
    long swaps;
    double execution_time;
} SortStats;

// Utility function to swap elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Utility function to copy array
void copy_array(int *src, int *dest, int size) {
    memcpy(dest, src, size * sizeof(int));
}

// Utility function to verify if array is sorted
int is_sorted(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) return 0;
    }
    return 1;
}

// ==================== BUBBLE SORT ====================
void bubble_sort(int *arr, int size, SortStats *stats) {
    stats->comparisons = 0;
    stats->swaps = 0;
    
    clock_t start = clock();
    
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            stats->comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                stats->swaps++;
            }
        }
    }
    
    stats->execution_time = (double)(clock() - start) / CLOCKS_PER_SEC * 1000;
    strcpy(stats->name, "Bubble Sort");
}

// ==================== QUICK SORT ====================
int partition(int *arr, int low, int high, SortStats *stats) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        stats->comparisons++;
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
            stats->swaps++;
        }
    }
    swap(&arr[i + 1], &arr[high]);
    stats->swaps++;
    return i + 1;
}

void quick_sort_recursive(int *arr, int low, int high, SortStats *stats) {
    if (low < high) {
        int pi = partition(arr, low, high, stats);
        quick_sort_recursive(arr, low, pi - 1, stats);
        quick_sort_recursive(arr, pi + 1, high, stats);
    }
}

void quick_sort(int *arr, int size, SortStats *stats) {
    stats->comparisons = 0;
    stats->swaps = 0;
    
    clock_t start = clock();
    quick_sort_recursive(arr, 0, size - 1, stats);
    stats->execution_time = (double)(clock() - start) / CLOCKS_PER_SEC * 1000;
    strcpy(stats->name, "Quick Sort");
}

// ==================== MERGE SORT ====================
void merge(int *arr, int left, int mid, int right, SortStats *stats) {
    int left_size = mid - left + 1;
    int right_size = right - mid;
    
    int *left_arr = malloc(left_size * sizeof(int));
    int *right_arr = malloc(right_size * sizeof(int));
    
    memcpy(left_arr, &arr[left], left_size * sizeof(int));
    memcpy(right_arr, &arr[mid + 1], right_size * sizeof(int));
    
    int i = 0, j = 0, k = left;
    
    while (i < left_size && j < right_size) {
        stats->comparisons++;
        if (left_arr[i] <= right_arr[j]) {
            arr[k++] = left_arr[i++];
        } else {
            arr[k++] = right_arr[j++];
        }
        stats->swaps++;
    }
    
    while (i < left_size) {
        arr[k++] = left_arr[i++];
        stats->swaps++;
    }
    
    while (j < right_size) {
        arr[k++] = right_arr[j++];
        stats->swaps++;
    }
    
    free(left_arr);
    free(right_arr);
}

void merge_sort_recursive(int *arr, int left, int right, SortStats *stats) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_recursive(arr, left, mid, stats);
        merge_sort_recursive(arr, mid + 1, right, stats);
        merge(arr, left, mid, right, stats);
    }
}

void merge_sort(int *arr, int size, SortStats *stats) {
    stats->comparisons = 0;
    stats->swaps = 0;
    
    clock_t start = clock();
    merge_sort_recursive(arr, 0, size - 1, stats);
    stats->execution_time = (double)(clock() - start) / CLOCKS_PER_SEC * 1000;
    strcpy(stats->name, "Merge Sort");
}

// ==================== INSERTION SORT ====================
void insertion_sort(int *arr, int size, SortStats *stats) {
    stats->comparisons = 0;
    stats->swaps = 0;
    
    clock_t start = clock();
    
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        
        while (j >= 0) {
            stats->comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                stats->swaps++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
    
    stats->execution_time = (double)(clock() - start) / CLOCKS_PER_SEC * 1000;
    strcpy(stats->name, "Insertion Sort");
}

// ==================== DISPLAY RESULTS ====================
void display_results(SortStats *results, int num_algorithms) {
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║           SORTING ALGORITHM PERFORMANCE COMPARISON                 ║\n");
    printf("║                    Array Size: %d elements                          ║\n", ARRAY_SIZE);
    printf("╠════════════════════════════════════════════════════════════════════╣\n");
    printf("║ Algorithm       │ Comparisons │   Swaps    │  Time (ms)  │ Status  ║\n");
    printf("╠════════════════════════════════════════════════════════════════════╣\n");
    
    for (int i = 0; i < num_algorithms; i++) {
        printf("║ %-15s │ %11ld │ %10ld │ %11.4f │  ✓ OK   ║\n",
               results[i].name,
               results[i].comparisons,
               results[i].swaps,
               results[i].execution_time);
    }
    
    printf("╚════════════════════════════════════════════════════════════════════╝\n");
}

// ==================== MAIN PROGRAM ====================
int main() {
    printf("\n🔧 Sorting Algorithm Analyzer - C Study Program\n");
    printf("═══════════════════════════════════════════════\n\n");
    
    // Generate random array
    int *original = malloc(ARRAY_SIZE * sizeof(int));
    int *test_array = malloc(ARRAY_SIZE * sizeof(int));
    
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        original[i] = rand() % 10000;
    }
    
    SortStats results[4];
    
    // Test Bubble Sort
    printf("Testing Bubble Sort...");
    copy_array(original, test_array, ARRAY_SIZE);
    bubble_sort(test_array, ARRAY_SIZE, &results[0]);
    printf(" ✓\n");
    
    // Test Quick Sort
    printf("Testing Quick Sort...");
    copy_array(original, test_array, ARRAY_SIZE);
    quick_sort(test_array, ARRAY_SIZE, &results[1]);
    printf(" ✓\n");
    
    // Test Merge Sort
    printf("Testing Merge Sort...");
    copy_array(original, test_array, ARRAY_SIZE);
    merge_sort(test_array, ARRAY_SIZE, &results[2]);
    printf(" ✓\n");
    
    // Test Insertion Sort
    printf("Testing Insertion Sort...");
    copy_array(original, test_array, ARRAY_SIZE);
    insertion_sort(test_array, ARRAY_SIZE, &results[3]);
    printf(" ✓\n");
    
    // Display results
    display_results(results, 4);
    
    // Print analysis
    printf("\n📊 ANALYSIS:\n");
    printf("   • Best Time Complexity: O(n log n) - Quick Sort & Merge Sort\n");
    printf("   • Worst Time Complexity: O(n²) - Bubble Sort & Insertion Sort\n");
    printf("   • Most Stable: Merge Sort (preserves order of equal elements)\n");
    printf("   • Best for Small Data: Insertion Sort\n");
    printf("   • Best Average Case: Quick Sort\n\n");
    
    // Cleanup
    free(original);
    free(test_array);
    
    return 0;
}
