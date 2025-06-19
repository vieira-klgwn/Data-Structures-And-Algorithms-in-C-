#include <iostream>
using namespace std;

// Function to partition the array
int partition(int a[], int s, int e) {
    int i = s;
    int pivot = a[e];
    for (int j = s; j < e; j++) {
        if (a[j] < pivot) {
            
            swap(a[i], a[j]);
            i++;
        }
    }
    swap(a[i], a[e]);
    return i;
}

// Function for quick sort
void quickSort(int a[], int s, int e) {
    if (s >= e) {
        return;
    }

    int p = partition(a, s, e);
    quickSort(a, s, p - 1);
    quickSort(a, p + 1, e);
}

int main() {
    int a[] = {2, 1, 3, 4, 56, -2};
    int n = sizeof(a) / sizeof(a[0]);                                                                                                 // Calculate size of the array

    quickSort(a, 0, n - 1); // Use correct array size

    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }

    return 0;
}
