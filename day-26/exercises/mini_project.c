/*
 * Day 26 - Mini project: Console sorting visualizer
 *
 * Implement bubble sort, insertion sort, and selection sort so that
 * each one prints the full array state after every comparison/swap
 * (or shift) using an ASCII bar chart (print '*' proportional to each
 * value). Let the user pick which algorithm to run via a menu, then
 * animate it step by step on a small fixed array.
 *
 * TODO:
 *  1. Implement print_bars() to draw the current array as bars.
 *  2. Implement bubble_sort_visual(), insertion_sort_visual(), and
 *     selection_sort_visual() so each calls print_bars() after every
 *     meaningful step (swap or shift).
 *  3. Implement the menu in main() to let the user choose an algorithm.
 */

#include <stdio.h>

#define ARRAY_SIZE 10

void print_bars(const int arr[], int n) {
    // TODO: for each element, print its index/value then that many '*'
}

void bubble_sort_visual(int arr[], int n) {
    // TODO: bubble sort, calling print_bars(arr, n) after each swap
}

void insertion_sort_visual(int arr[], int n) {
    // TODO: insertion sort, calling print_bars(arr, n) after each shift/insert
}

void selection_sort_visual(int arr[], int n) {
    // TODO: selection sort, calling print_bars(arr, n) after each swap
}

int main(void) {
    int data[ARRAY_SIZE] = {8, 3, 9, 1, 6, 2, 7, 4, 10, 5};

    printf("Console Sorting Visualizer\n");
    printf("1. Bubble sort\n");
    printf("2. Insertion sort\n");
    printf("3. Selection sort\n");
    printf("Choice: ");

    int choice = 0;
    if (scanf("%d", &choice) != 1) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    // TODO: dispatch to the chosen *_visual() function on a copy of `data`

    return 0;
}
