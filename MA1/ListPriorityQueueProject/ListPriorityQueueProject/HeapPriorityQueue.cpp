#include "HeapPriorityQueue.h"
#include <iostream>

// TODO: Implement the constructor
HeapPriorityQueue::HeapPriorityQueue() {
    // Initialize size to 0
    size = 0;
}

// TODO: Implement the destructor
HeapPriorityQueue::~HeapPriorityQueue() {
    // Cleanup if necessary
    // I don't think we need to cleanup
}

// TODO: Implement the copy constructor
HeapPriorityQueue::HeapPriorityQueue(const HeapPriorityQueue& other) {
    // Copy size
    size = other.size;
    // Copy heap
    int index = 0;
    while (index < size){
        heap[index] = other.heap[index];
        index ++;
    }
}

// TODO: Implement the copy assignment operator
HeapPriorityQueue& HeapPriorityQueue::operator=(const HeapPriorityQueue& other) {
    // Assign heap elements and size properly
    // Copy size
    size = other.size;
    // Copy heap
    int index = 0;
    while (index < size){
        heap[index] = other.heap[index];
        index ++;
    }
    return *this;
}

// TODO: Implement enqueue function
void HeapPriorityQueue::enqueue(const string& str, int priority) {
    // Insert new PrinterJob(str, priority) while maintaining heap order using percolateUp
    // Create new PrinterJob
    PrinterJob newInfo(str, priority);
    
    // Check if the heap is full
    if(size >= 100){
        // If yes, let the user know and return
        cout << "Heap is full. Cannot add" << endl;
        return;
    }

    // If the heap is not full insert the new printerjob using percolateUp
    // add the new PrinterJob at the end, position size
    heap[size] = newInfo;

    // Use percolateUp to make sure the heap is in order
    percolateUp(size);

    // Since we just added a new PrinterJob, increase size
    size++;
}

// TODO: Implement printJobs function
void HeapPriorityQueue::printJobs() {
    // Print and remove PrinterJobs from the heap in priority order and using percolateDown as necessary
    
    // Loop until the heap is empty
    while(size > 0){
        // Print the PrinterJob from the front
        // print in the format of "string priority"
        cout << "" << heap[0].printString << " (Priority: " << heap[0].priority << ")" << endl;

        // Remove the PrinterJob from the front
        // Make the front be equal to the very last element
        heap[0] = heap[size-1];

        // Since we removed, decrease the size by 1
        size--;

        // Use percolateDown to make sure the heap is in order
        percolateDown(0);
    }

    // Once heap is empty and the print and removing PrinterJob is done, return
    return;
}

// TODO: Implement percolateUp function
void HeapPriorityQueue::percolateUp(int index) {
    // Maintain heap order when inserting a new PrinterJob
    // index == 0, that means there is only one element in there so no need to re-order
    if(index == 0){
        return;
    }

    // Loop until re-order is done
    while (index > 0){
        // Get the value of the position of where we are comparing the current index to
        int tempInt = (index - 1) / 2;

        // Check if the priority at index is less than the priority at tempInt
        if(heap[tempInt].priority > heap[index].priority){
            // If it is smaller, swap them
            PrinterJob tempJob = heap[index];
            heap[index] = heap[tempInt];
            heap[tempInt] = tempJob;

            // After swapping, update the index value to tempInt
            index = tempInt;
        }else{
            //If we don't need to do swap, break
            break;
        }
    }
}

// TODO: Implement percolateDown function
void HeapPriorityQueue::percolateDown(int index) {
    // Maintain heap order when removing a PrinterJob
    // If there is only one element, no need to re-order
    if(size == 1){
        return;
    }

    // Loop until re-order is done
    while ((index*2) + 1 < size){
        // Get the value of the position of where we are comparing the current index to
        int tempIntRight = (index * 2) + 2;
        int tempIntLeft = (index * 2) + 1;
        // This bool variable is used to check if the right is smaller than left
        bool rightSmaller = false;

        // Check if the right index is within the range
        if(tempIntRight < size){
            //Check if the right or left is bigger
            if(heap[tempIntRight].priority < heap[tempIntLeft].priority){
                // If the right heap is smaller than left, make it true
                rightSmaller = true;
            }
        }

        // Check if right or left is greater
        if(rightSmaller){
            // check if the current index priority is greater than the right
            if(heap[tempIntRight].priority < heap[index].priority){
                // If it's greater, do the rotation
                PrinterJob tempJob = heap[index];
                heap[index] = heap[tempIntRight];
                heap[tempIntRight] = tempJob;

                // After swapping, update the index value to tempInt
                index = tempIntRight;
            }else{
                // If we don't need to rotate anymore, break
                break;
            }
        }else{
            // check if the current index priority is greater than the left
            if(heap[tempIntLeft].priority < heap[index].priority){
                // If it's greater, do the rotation
                PrinterJob tempJob = heap[index];
                heap[index] = heap[tempIntLeft];
                heap[tempIntLeft] = tempJob;

                // After swapping, update the index value to tempInt
                index = tempIntLeft; 
            }else{
                // If we don't need to rotate anymore, break
                break;
            }
        }
    }
}
