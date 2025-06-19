#include <iostream>
using namespace std;

void mergeArrays(int x[], int y[], int a[], int s, int e) {
    int mid = (s + e) / 2;
    int i = s;
    int j = mid + 1;
    int k = s;

    // Merge the arrays x and y into a
    while (i <= mid && j <= e) {
        if (x[i] < y[j]) {
            a[k] = x[i];
            i++;
        } else {
            a[k] = y[j];
            j++;
        }
        k++;
    }

    // Copy any remaining elements from x
    while (i <= mid) {
        a[k] = x[i];
        i++;
        k++;
    }

    // Copy any remaining elements from y
    while (j <= e) {
        a[k] = y[j];
        j++;
        k++;
    }
}

void mergeSort(int a[], int s, int e) {
    if (s >= e) {
        return;
    }

    int mid = (s + e) / 2;
    int x[100], y[100];

    // Copy the left half into x
    for (int i = s; i <= mid; i++) {
        x[i] = a[i];
    }

    // Copy the right half into y
    for (int i = mid + 1; i <= e; i++) {
        y[i] = a[i];
    }

    // Recursively sort the left and right halves
    mergeSort(x, s, mid);
    mergeSort(y, mid + 1, e);

    // Merge the sorted halves back into a
    mergeArrays(x, y, a, s, e);
}

int main() {
    int a[] = {7, 3, 10, 5, 6, 2, -5};
    int n = sizeof(a) / sizeof(a[0]);

    mergeSort(a, 0, n - 1);

    // Print the sorted array
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }

    return 0;
}
