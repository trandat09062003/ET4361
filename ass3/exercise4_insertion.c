/*
 * Exercise 4
 * Re-implement insertion sort using pointers and pointer arithmetic
 * instead of array indexing.
 *
 * We use a global array arr[] for simplicity, matching the lecture style.
 */

#include <stdio.h>

static int arr[] = {42, 5, 17, 9, 30, 1, 25, 13};

#define ARRAY_LEN (int)(sizeof arr / sizeof arr[0])

/* shift_element: given a pointer to an out-of-place element in arr[],
 * move previous elements down until the correct insertion point is found,
 * then insert the element.
 */
void shift_element(int *pElement) {
    int value = *pElement;
    int *p = pElement;

    /* move elements one position to the right until correct location */
    while (p > arr && *(p - 1) > value) {
        *p = *(p - 1);
        p--;
    }
    *p = value;
}

/* insertion_sort: main loop of insertion sort using pointers */
void insertion_sort(void) {
    int *p;

    for (p = arr + 1; p < arr + ARRAY_LEN; p++) {
        if (*p < *(p - 1)) {
            shift_element(p);
        }
    }
}

int main(void) {
    int i;

    printf("Before sort:\n");
    for (i = 0; i < ARRAY_LEN; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    insertion_sort();

    printf("After sort:\n");
    for (i = 0; i < ARRAY_LEN; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

