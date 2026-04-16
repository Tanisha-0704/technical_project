    #include <stdio.h>

int findDuplicate(int arr[], int n) {
    int sum = 0;
    
    for(int i = 0; i < n; i++) {
        sum += arr[i];
    }
    
    int expectedSum = (n - 1) * n / 2;
    
    return sum - expectedSum;  // Duplicate number
}

int main() {
    int arr[] = {1, 3, 4, 2, 5, 3};  // 3 is duplicated
    int n = sizeof(arr) / sizeof(arr[0]);
    
    int duplicate = findDuplicate(arr, n);
    
    printf("Duplicate number is: %d\n", duplicate);
    return 0;
}

