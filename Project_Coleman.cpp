#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <string>
#include <algorithm>
#include <filesystem>

using namespace std;

vector<int> readNumbers(const string& filename) {
    ifstream in(filename);
    if (!in) {
        cerr << "Error: Cannot open input file " << filename << endl;
        exit(1);
    }
    vector<int> data;
    int num;
    while (in >> num) data.push_back(num);
    return data;
}

void writeNumbers(const string& filename, const vector<int>& data) {
    ofstream out(filename);
    if (!out) {
        cerr << "Error: Cannot write to file " << filename << endl;
        return;
    }
    for (int num : data) out << num << "\n";
}

void countingSort(vector<int>& arr) {
    if (arr.empty()) return;
    int maxVal = *max_element(arr.begin(), arr.end());
    vector<int> count(maxVal + 1, 0);
    for (int num : arr) count[num]++;
    int index = 0;
    for (int i = 0; i <= maxVal; ++i)
        while (count[i]--) arr[index++] = i;
}

void insertionSort(vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(vector<int>& arr) {
    for (size_t i = 0; i < arr.size(); ++i) {
        size_t minIdx = i;
        for (size_t j = i + 1; j < arr.size(); ++j)
            if (arr[j] < arr[minIdx]) minIdx = j;
        swap(arr[i], arr[minIdx]);
    }
}

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j)
        if (arr[j] < pivot) swap(arr[++i], arr[j]);
    swap(arr[i + 1], arr[high]);
    return i + 1;
}
void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> L(arr.begin() + left, arr.begin() + mid + 1);
    vector<int> R(arr.begin() + mid + 1, arr.begin() + right + 1);
    int i = 0, j = 0, k = left;
    while (i < L.size() && j < R.size())
        arr[k++] = (L[i] < R[j]) ? L[i++] : R[j++];
    while (i < L.size()) arr[k++] = L[i++];
    while (j < R.size()) arr[k++] = R[j++];
}
void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void heapify(vector<int>& arr, int n, int i) {
    int largest = i, l = 2*i + 1, r = 2*i + 2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}
void heapSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n/2 - 1; i >= 0; --i) heapify(arr, n, i);
    for (int i = n - 1; i > 0; --i) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

int main() {
    cout << "Working directory: " << filesystem::current_path() << endl;

    vector<int> original = readNumbers("c:\\Users\\quinc\\Downloads\\numbers.txt");

    vector<string> methods = {
        "counting", "insertion", "selection", "quick", "merge", "heap"
    };

    for (const auto& method : methods) {
        cout << "Starting " << method << " sort...\n";
        vector<int> data = original;
        auto t1 = chrono::high_resolution_clock::now();

        if (method == "counting") countingSort(data);
        else if (method == "insertion") insertionSort(data);
        else if (method == "selection") selectionSort(data);
        else if (method == "quick") quickSort(data, 0, data.size() - 1);
        else if (method == "merge") mergeSort(data, 0, data.size() - 1);
        else if (method == "heap") heapSort(data);

        auto t2 = chrono::high_resolution_clock::now();
        double duration = chrono::duration<double>(t2 - t1).count();

        cout << method << " sort took " << duration << " seconds.\n";
        writeNumbers(method + "_sorted.txt", data);
    }

    cout << "All sorting complete.\n";
    return 0;
}