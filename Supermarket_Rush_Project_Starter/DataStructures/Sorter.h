#pragma once

// Sorting on an array of elements (we always sort arrays of POINTERS, so
// no Product or Customer is ever copied).
template <typename T>
class Sorter {
private:
    // Merges arr[low..mid] and arr[mid+1..high] using tmp as scratch space.
    // Takes from the left half unless the right element must come first,
    // so equal elements keep their order (stable).
    template <typename Compare>
    static void merge(T* arr, T* tmp, int low, int mid, int high, Compare comp) {
        int i = low, j = mid + 1, k = low;
        while (i <= mid && j <= high) {
            if (comp(arr[j], arr[i])) tmp[k++] = arr[j++];
            else                      tmp[k++] = arr[i++];
        }
        while (i <= mid)  tmp[k++] = arr[i++];
        while (j <= high) tmp[k++] = arr[j++];
        for (int x = low; x <= high; x++) arr[x] = tmp[x];
    }

    template <typename Compare>
    static void mergeSortHelper(T* arr, T* tmp, int low, int high, Compare comp) {
        if (low >= high) return;
        int mid = low + (high - low) / 2;
        mergeSortHelper(arr, tmp, low, mid, comp);
        mergeSortHelper(arr, tmp, mid + 1, high, comp);
        merge(arr, tmp, low, mid, high, comp);
    }

public:
    // Merge sort: O(n log n) in the best, average AND worst case (quick sort with
    // a last-element pivot is O(n^2) on already sorted data). Needs O(n) extra space.
    // comp(a, b) must return true when a has to come BEFORE b.
    template <typename Compare>
    static void mergeSort(T* arr, int size, Compare comp) {
        if (arr == nullptr || size <= 1) return;
        T* tmp = new T[size];
        mergeSortHelper(arr, tmp, 0, size - 1, comp);
        delete[] tmp;
    }
};