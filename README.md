[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/n182apE4)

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

1. A comparison of the performance between the brute force and Dijkstra's algorithms based on your experimental results. 

        Based on the experimental results shown in the screenshot, Dijkstra’s algorithm consistently takes less time and was more consistent compared to Brute force algorithm. The average time for Brute force algorithm was 28.709 ms, while the average time for Dijkstra’s algorithm was 8.5158 ms. This shows that the time duration Brute force algorithm took was about 3 times more than Dijkstra’s algorithm. Additionally, the standard deviation for Brute force algorithm was 3.01305 ms, and the Dijkstra’s algorithm was 0.308612 ms. This shows that Dijkstra’s algorithms had a less standard deviation meaning the trial durations were extreamely closer around the average. This shows that the Dijkstra’s algorithm has better consistent performance compared to brute force algorithm. Overall, Dijkstra’s algorithms resulted in a shorter durations and more consistent performance making it be more efficient to find the shortest paths.

2. An explanation of why you think Dijkstra's algorithm significantly outperforms the brute force approach. 
        
        I believe Dijkstra’s algorithm significantly outperforms the Brute force algorithm since it uses priority queue to avoid redundant work unlike how Brute force relax the edges and cities repeatedly until no changes occur. Dijkstra’s algorithm efficiently selects the next city by only choosing the shortest known distance. By doing this, it avoids the redundant work that is unnecessary in the process. However, in Brute force algorithm, it does the relaxing process which takes more time. Since it doesn’t use priority queues, it doesn’t know which city or path to priorities causing it to have an average duration of 3 times longer than Dijkstra’s algorithms. Therefore, the Dijkstra's algorithm performs more efficiently than the Brute force algorithms.

3. Any challenges you encountered and how you overcame them. 
        
        One challenge I faced when I was coding the bruteForceShortestPath function was to find out how to get the Dijkstra’s algorithm to focus only on the shortest path and to avoid doing unnecessary steps like re-visiting a city we already visited. I thought about it for a moment, sketched a sample graph, and followed the graph while pretending to be the program. I also revisited the lecture slides shown in class, and I noticed that the example the professor showed us had two arrays and one of it tracked the shortest path to that city. This made me figure out that I needed to create a way to keep track of cities I already visited. I decided to create map<string, bool> visited; which saves each city and a bool variable that shows whether we already visited that city and found the shortest path. In addition to creating the map, I wrote:
            if(visited[city]){
                //If yes, skip it
                continue;
            }
        Which checks if the current city has found the shortest path. If it has, it will call continue and skips the current city and goes to the next one. If we have not, we go find the shortest distance by the operation that is written after this if statement.

---------------------------------------------------------------------