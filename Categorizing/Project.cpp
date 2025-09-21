#include <iostream>
using namespace std;

inline void swapNumbers(int &x, int &y)
{
    int temp = x;
    x = y;
    y = temp;
}

void selectionSort(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int smallestIndex = i;
        for (int j = i + 1; j < size; j++)
        {
            if (arr[j] < arr[smallestIndex])
            {
                smallestIndex = j;
            }
        }
        if (smallestIndex != i)
        {
            swapNumbers(arr[i], arr[smallestIndex]);
        }
    }
}

void mergeArrays(int arr[], int left, int mid, int right)
{
    int leftSize = mid - left + 1;
    int rightSize = right - mid;

    int *leftArr = new int[leftSize];
    int *rightArr = new int[rightSize];

    for (int i = 0; i < leftSize; i++)
    {
        leftArr[i] = arr[left + i];
    }
    for (int j = 0; j < rightSize; j++)
    {
        rightArr[j] = arr[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;
    while (i < leftSize && j < rightSize)
    {
        if (leftArr[i] <= rightArr[j])
        {
            arr[k++] = leftArr[i++];
        }
        else
        {
            arr[k++] = rightArr[j++];
        }
    }
    while (i < leftSize)
        arr[k++] = leftArr[i++];
    while (j < rightSize)
        arr[k++] = rightArr[j++];

    delete[] leftArr;
    delete[] rightArr;
}

void mergeSort(int arr[], int left, int right)
{
    if (left >= right)
        return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    mergeArrays(arr, left, mid, right);
}

int linearSearch(int arr[], int size, int target)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == target)
            return i;
    }
    return -1;
}

int binarySearch(int arr[], int size, int target)
{
    int low = 0, high = size - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target)
            return mid;
        else if (arr[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void displayArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main()
{
    int n;
    cout << "Enter number of elements: ";
    if (!(cin >> n) || n <= 0)
    {
        cout << "Invalid input size." << endl;
        return 0;
    }

    int *arr = new int[n];
    cout << "Enter " << n << " numbers: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    bool sorted = false;
    int choice;

    do
    {
        cout << endl
             << "==== MENU ====" << endl;
        cout << "1. Selection Sort" << endl;
        cout << "2. Merge Sort" << endl;
        cout << "3. Linear Search" << endl;
        cout << "4. Binary Search" << endl;
        cout << "5. Exit" << endl;
        cout << endl
             << "==============" << endl;
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            selectionSort(arr, n);
            sorted = true;
            cout << "Array after Selection Sort: ";
            displayArray(arr, n);
            break;
            cout << "==============" << endl;

        case 2:
            mergeSort(arr, 0, n - 1);
            sorted = true;
            cout << "Array after Merge Sort: ";
            displayArray(arr, n);
            break;
            cout << "==============" << endl;

        case 3:
        {
            int key;
            cout << "Enter value to search (Linear): ";
            cin >> key;
            int pos = linearSearch(arr, n, key);
            if (pos != -1)
                cout << "Found at index " << pos << endl;
            else
                cout << "Value not found." << endl;
            break;
        }
            cout << "==============" << endl;

        case 4:
        {
            if (!sorted)
            {
                cout << "Array not sorted. Sorting first using Merge Sort..." << endl;
                mergeSort(arr, 0, n - 1);
                sorted = true;
                cout << "Sorted Array: ";
                displayArray(arr, n);
            }

            int key;
            cout << "Enter value to search (Binary): ";
            cin >> key;
            int pos = binarySearch(arr, n, key);
            if (pos != -1)
                cout << "Found at index " << pos << endl;
            else
                cout << "Value not found." << endl;
            break;
        }
            cout << "==============" << endl;

        case 5:
            cout << "Exited from program Successfully." << endl;
            break;
            cout << "==============" << endl;

        default:
            cout << "Invalid option. Try again." << endl;
        }
        cout << "==============" << endl;

    } while (choice != 5);

    delete[] arr;
    return 0;
}
