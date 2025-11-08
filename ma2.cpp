#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>
#include <numeric>
#include <cmath>

using namespace std;
void recursiveQuickSort(vector<int> &arr, int left, int right);

void insertionSort(vector<int> &arr)
{
    for (size_t i = 1; i < arr.size(); ++i)
    {
        int key = arr[i];
        size_t j = i;
        while (j > 0 && arr[j - 1] > key)
        {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = key;
    }
}

void quickSort(vector<int> &arr)
{
    // TODO: Implement quicksort
    // You might have to create another function to properly implement quicksort. This is ok
    
    //First check if the array is empty or not
    if(arr.empty()){
        //if yes return
        return;
    }
    // If not we will call the recusive quick sort function
    recursiveQuickSort(arr, 0, arr.size()-1);
}

// I referenced the class power point for this function
void recursiveQuickSort(vector<int> &arr, int left, int right){
    // Quick sort will sort the array recursively splitting the array by the pivot position 
    // Check if the leftindex is less than the rightIndex
    if(left < right){
        // Get the pivot index which will be the middle value of left and right
        int pivotIndex = (left + right)/2;
        // Get the element for that pivot index and save it to the variable
        int pivotElement = arr[pivotIndex];
        // Make a copy of the left and right index
        int leftIndex = left;
        int rightIndex = right;

        // We will loop so all the values less than the pivot element will be on the left side and all elements greater will be on the right side
        // Loop until the left and right index cross over
        while(leftIndex <= rightIndex){
            // We will increase the left index by 1 until the left element is greater than the pivot element
            while(arr[leftIndex] < pivotElement){
                leftIndex++;
            }
            // We will decrease the right index by 1 until the right element is less than the pivot element
            while(arr[rightIndex] > pivotElement){
                rightIndex--;
            }
            // After increasing the left and decreasing the right indexes, we check if they haven't cross over
            if(leftIndex <= rightIndex){
                // if they have not crossover, we will swap the left element and right element
                int temp = arr[leftIndex];
                arr[leftIndex] = arr[rightIndex];
                arr[rightIndex] = temp;
                // After swapping, increase left index and decrease right index so we can start comparing again from the next index
                leftIndex++;
                rightIndex--;
            }
        }

        // After shifting elements, meaning all elements value less than pivot is on left and greater is on right, we will sort each side
        // This will recursively sort the left of the pivot 
        recursiveQuickSort(arr, left, rightIndex);
        // This will recursively sort the right of the pivot.
        recursiveQuickSort(arr, leftIndex, right);
    }
}

// Referenced the class powerpoint and geeks for geek for this function
void shellSort(vector<int> &arr)
{
    // TODO: Implement shell sort

    // First get the array size
    int arrSize = arr.size();
    
    // I'm using Knuth's Sequence for my shellsort
    // start with gap size 1
    int gap = 1;
    // Increase gap size by *3+1 while it is lower than arrSize/3
    while(gap < arrSize/3){
        gap = gap*3+1;
    }
    // We will loop until the gap value is 0
    while (gap>0){
        // We will compare elements using this gap size until we reach the end of the vector
        for (int i = gap; i < arrSize; i++){
            // store the current index value and save the current array element value
            int current = i;
            // Get a copy of that current index value
            int temp = arr[current];
            // while the current index size is greater than the gap size and while the current element (the element stored in temp) is less than the comparing element
            // we will shift the current element with the comapring element
            while((current >= gap) && (arr[current - gap] > temp)){
                // If the current is less than the comparing element, shift the comparing element to the current position
                arr[current] = arr[current-gap];
                // decrease the current index size by gap so we can do the next comparison
                current -= gap;
            }
            // when we find the correct location, we will place the original element value which is stored in temp to their correct location
            arr[current] = temp;
        }
        // Each pass, reduce the gap size by /3
        gap /=3;
    }
}


void printStatistics(const vector<double> &durations)
{
    double minTime = *min_element(durations.begin(), durations.end());
    double maxTime = *max_element(durations.begin(), durations.end());
    double avgTime = accumulate(durations.begin(), durations.end(), 0.0) / durations.size();

    double variance = 0.0;
    for (double t : durations)
    {
        variance += (t - avgTime) * (t - avgTime);
    }
    double stdDev = sqrt(variance / durations.size());

    cout << "\n=== Statistics ===\n";
    cout << "Min Time: " << minTime << " ms\n";
    cout << "Max Time: " << maxTime << " ms\n";
    cout << "Average Time: " << avgTime << " ms\n";
    cout << "Standard Deviation: " << stdDev << " ms\n";
}

int main()
{
    // Size of the collection
    const int N = 10000;
    // Max limit for the random generation
    const int MAX_VAL = 100000;
    // Total trial (use the same for other sorting algorithms)
    const int TRIALS = 10;

    srand(static_cast<unsigned>(time(nullptr)));

    vector<double> insertionSortDuration;
    vector<double> quickSortDuration;
    vector<double> shellSortDuration;

    cout<< "===== INSERTION SORT ====="<<endl;
    for (int trial = 0; trial < TRIALS; ++trial)
    {
        vector<int> data(N);
        // Generate 10,000 random numbers and populate data
        for (int i = 0; i < N; ++i)
        {
            data[i] = rand() % (MAX_VAL + 1);
        }

        auto start = chrono::high_resolution_clock::now();
        insertionSort(data); // sort data
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double, milli> elapsed = end - start;
        insertionSortDuration.push_back(elapsed.count());

        cout << "Trial " << trial + 1 << " duration: " << elapsed.count() << " ms\n";
    }
    printStatistics(insertionSortDuration);

    cout<< "\n\n===== QUICK SORT ====="<<endl;
    // TODO: Similar to Insertion Sort Do analysis of Quicksort
    // Doing the same thing for quickSort
    for (int trial = 0; trial < TRIALS; ++trial)
    {
        vector<int> data(N);
        // Generate 10,000 random numbers and populate data
        for (int i = 0; i < N; ++i)
        {
            data[i] = rand() % (MAX_VAL + 1);
        }

        auto start = chrono::high_resolution_clock::now();
        quickSort(data); // quicksort data
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double, milli> elapsed = end - start;
        quickSortDuration.push_back(elapsed.count());

        cout << "Trial " << trial + 1 << " duration: " << elapsed.count() << " ms\n";
    }
    printStatistics(quickSortDuration);

    cout<< "\n\n===== SHELL SORT ====="<<endl;
    // TODO: Similar to Insertion Sort Do analysis of Shellsort (try various increment sequences)
    // Doing the same thing for shellSort
    for (int trial = 0; trial < TRIALS; ++trial)
    {
        vector<int> data(N);
        // Generate 10,000 random numbers and populate data
        for (int i = 0; i < N; ++i)
        {
            data[i] = rand() % (MAX_VAL + 1);
        }

        auto start = chrono::high_resolution_clock::now();
        shellSort(data); // shellsort data
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double, milli> elapsed = end - start;
        shellSortDuration.push_back(elapsed.count());

        cout << "Trial " << trial + 1 << " duration: " << elapsed.count() << " ms\n";
    }
    printStatistics(shellSortDuration);
    return 0;
}
