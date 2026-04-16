
//Write a code to find the peak element in C

# include<stdio.h>
int main;

int findPeak(int arr[], int n) {
    int i;

    // Check first element
    if (n == 1 || arr[0] >= arr[1])
        return 0;

    // Check middle elements
    for (i = 1; i < n - 1; i++) {
        if (arr[i] >= arr[i - 1] && arr[i] >= arr[i + 1])
            return i;
    }

    // Check last element
    if (arr[n - 1] >= arr[n - 2])
        return n - 1;

    return -1;
}

int main() {
    int arr[] = {1, 3, 20, 4, 1, 0};
    int n = sizeof(arr) / sizeof(arr[0]);

    int peak = findPeak(arr, n);

    printf("Peak element index: %d\n", peak);
    printf("Peak element value: %d\n", arr[peak]);

    return 0;
}
