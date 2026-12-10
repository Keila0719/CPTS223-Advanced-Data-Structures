[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Vd8os_ov)
# WSU_CPTS223_MA2
Skeleton code for MA2

---------------------------------------------------------------------

How to run the code:
        1.  Open WSL: If you don't have WSL, follow the Microsoft guide to install WSL.
        2.  Clone GitHub Repository: run the following in WSL
            a.  git clone https://github.com/WSU-CPTS-223/ma2-sorting-algorithm-comparison-Keila0719.git
            b.  Navigate into the cloned folder: cd repo-name
        3.  Install Build Tools: run the following in WSL to install the build tool.
            a.  Sudo apt update
            b.  Sudo apt install build-essential git
        4. Change directory into the project folder
        5. Run : make
        6. Run the Program : ./main

---------------------------------------------------------------------

QUESTIONS:
    1. A comparison of the performance of the three sorting algorithms based on your experimental results.
        - Based on my experimental results, these are the statics of the durations for each sort:
            Insertion Sort: 
                    Min Time: 95.9527 ms
                    Max Time: 128.451 ms
                    Average Time: 102.725 ms
                    Standard Deviation: 9.87896 ms
                - The slowest out of the three. The complexity is O(n^2) which makes the duration to be way slower than the other two sorts

            Quick Sort: 
                    Min Time: 1.41116 ms
                    Max Time: 1.6003 ms
                    Average Time: 1.47165 ms
                    Standard Deviation: 0.072673 ms
                -	Quick Sort is the fastest out of three. The average complexity is O(n log n) which makes the duration to be significantly faster than Insertion and Shell sort. 

            Shell Sort: 
                    Min Time: 2.23485 ms
                    Max Time: 2.39185 ms
                    Average Time: 2.30541 ms
                    Standard Deviation: 0.0542403 ms
                -	The second fastest out of three. The complexity is O(n log^2 n) which makes the duration to be faster than Insertion Sort but slower than Quick sort.



    2. An explanation of why you believe one algorithm outperforms the others in this context.
        - For these three sorts, quick sort is the fastest, shell sort is next fastest, and insertion sort is the slowest. This is because each sort has different complexity.
            Insertion Sort:
                    - Insertion Sort works one element at a time. For each element, it compares if the current element is less than the left element value and if it is, it will swap. This will be repeated until the left element is not less than the current element value. Then we will increase the current index by one and do the same process until we reach the end. At the end, the complexity will be O(n^2) for the worst case. This is why the insertion sort is performs the slowest out of the three.

            Quick Sort:
                    - Quick Sort recursively sort the array by splitting the array half and working on the left and right side. It recursively splits that left and right side into half and again, working on each side. This repeats until the array is sorted. This allows the quick sort to have the average complexity of O(n log n). However, it is very rare but can have O(n^2) for the worst case if it initially gets the greatest or least value element for the pivot. Therefore, In most cases Quick Sort is the most efficient and performs the fastest.

            Shell Sort:
                    - Shell sorts improve on insertion sort by comparing the elements that are gap value apart and by using decreasing gap sequence. There are variations of gap sequences. In my case, I used the Knuth’s sequence. After getting the gap value, it will check the element that is gap value apart and compare the element values and find where the current element is placed. This will repeat each increment of gap value until the gap value is 0 or less. At the end the array will be sorted which allows the shell sort to have the complexity of O(n log^2 n). Which is why it is the second fastest.



    3. A description of the different Shell Sort gap sequences you experimented with, and which one you ultimately prefer and why.
            Original Shell Sequences: 
                    - This sequence decreases the gap by half until gap reaches 0 or less.
                    - Initially: Gap = arraySize/2 and decrease by gap = gap/2 for each pass
            Knuth Sequence:
                    - This sequence multiplies the gap by 3 and adds 1 while it is less than arraysize/3 and decrease by ga = gap/3 for each pass

            - At first, I tested the original Shell Sort gap sequence and next tested the Knuth Sequence. Original Shell Sort Sequence had an average time of 2.77641 ms and Knuth Sequence had an average time of 2.30541 ms. When comparing these two sequences, the Knuth Sequence had a faster time which made me decide to use Knuth Sequence for my Shell Sort function.

