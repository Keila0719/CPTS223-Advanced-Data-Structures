___________________________________________________________________________________________________________________________________________________________

How to run the code:
        1.  Open WSL: If you don't have WSL, follow the Microsoft guide to install WSL.
        2.  Clone GitHub Repository: run the following in WSL
            a.  git clone https://github.com/WSU-CPTS-223/pa5-micro-project-emergency-management-Keila0719.git
            b.  Navigate into the cloned folder: cd repo-name
        3.  Install Build Tools: run the following in WSL to install the build tool.
            a.  Sudo apt update
            b.  Sudo apt install build-essential git
        4. Change directory into the project folder
        5. Run : make
        6. Run the Program : ./main

___________________________________________________________________________________________________________________________________________________________

Create a README.md file documenting your design decisions, AI tool usage (where applicable), and confirming that your Dijkstra's implementation is from MA3.

    - I am confirming that Dijkstra’s implementation is from MA3

    - For this PA, the assignment was AI-friendly, and we were allowed to use AI for most of the parts except for Dijkstra function. Since I wanted to get some practice using AI while coding, I used the AI tool for most parts. The only AI tool I used was ChatGPT. The things I used the AI tool are for:
            o	Graph.hpp/Graph.cpp: For this file, I also used Ai on creating the function except for the Dijkstra function which is from MA3. Asking Ai was very simple and they created the functions like the graph construction of adding city and edges, accessors, and other functions that I used for the assignment. However, when asking the AI to implement this function, it wasn’t perfect. In some parts, it created something that was slightly different than what I wanted, and I needed to make some adjustments to them.
        
            o	Hospital.hpp file: Most of the functions in the Hospital.hpp file is very short and tedious since they only include constructors, accessors and operations with only one line of code, so I asked the AI to help me create these functions.
        
            o	Main.cpp: For the main file functions, I asked AI to create the basic shape of what will happen and after the AI was able to create the general operation of each function, I edited the functions so it will deal with each edge case that I stated later in this readme file.
        
            o	pairingHeap.hpp: I asked Ai to create functions like merges and some helpful operations like pop, peek, clear, and others that I will use in other functions when dealing with heap. When I asked the AI to create the merge functions, it created a min heap, so I needed to adjust that to be max heap.
        
            o	Patient.hpp: This was similar to Hospital.hpp where most of them were tedious functions like constructors, accessors, and operators, so I asked the AI to help me create these functions.
        
            o	PriorityQueue.hpp: Similar to pairingHeap file, I asked Ai to create functions like merge and helpful operations like insert, pop, peek, and others that I would use in other functions.
        
            o	When asking the AI, there were some things that they used that I didn’t know what they were, so I changed those parts to the code that I understood, or I searched online to understand what those codes do.

___________________________________________________________________________________________________________________________________________________________

After using AI for PA5, I learned that AI is very helpful for creating functions when we give good directions to them and it helps shorten the total time that we will be working on the project. At the same time, I learned AI, I also learned that it isn’t perfect and it sometimes needs human assistance to make the function perfect. 
Document your design decisions for edge cases in your README file

    -   Some edge cases in this project includes:
            o	Empty input
                        After the user inserts something, it will check if the input is empty or not.  If the user inserts an empty input, it will call continue and simply nothing happens. The user can type anything like nothing happened.

            o	Missing a component for that command (ex: no hospital name, no severity)
                        The code will check if all the components in a command exists, if it doesn’t have all the components, it won’t do the operations and prints out an error message.

            o	Wrong name for hospital
                        For my project, the hospital names need to have the exact spelling, and the first letter of the city name must be capitalized. So, when the user inserts a wrong name or when they have the first letter as a lower case, it will let them know by printing “Error: Does not exist in the map. It is case sensitive, make sure to enter the city that exists in the map.”

            o	Having seriousness being less than 1 or greater than 10
                        For the project, we only accept the seriousness of 1 to 10. When the user enters a seriousness of less than 1 or greater than 10, it will let the user know it needs to be from 1 to 10 by printing “Error: Severity must be between 1 and 10.”

            o	Closing a hospital that is already closed
                        If the hospital is already closed and they are trying to close it again, it will simply do the same operation as when they closed it the first time and print “Pullman hospital closed. No patients to transfer.”

            o	Trying to add patients when all hospitals are closed
                        When we try to add a patient to a hospital that is already closed, it will try to find the nearest hospital open. However, when all the hospitals are closed, we won’t be able to find any hospital open. In this case, it will let the user know that there is no open hospital to send the patient to by printing “ERROR: No open hospitals available!”

            o	Closing all hospitals when there are patients in the hospital
                        When we close a hospital with patients, they will be transferred to the nearest hospital but when all hospitals are closed and the last hospital is going to be closed, the patient won’t have a place to be transferred and they can’t be at a closed hospital so, they will be kicked out.

            o	The order of treatment when there are same seriousness patients
                        If they have the same Severity, it will be first come first serve and they would be treated in the order they came.

___________________________________________________________________________________________________________________________________________________________

When finding the nearest open hospital, you can then look up the pre-computed distances and select the closest open one. You should still implement Dijkstra's algorithm and explain your design decision in your README and video walkthrough.

    -	As suggested in the PA5 direction, I decided to pre-compute shortest paths from each city to all other cities at initialization time using Dijkstra function and store them in an appropriate data structure. 

    -	When creating the Dijkstra function, I referenced the design of the function bruteForceShortestPath(const string &start) that was given to us in ma3 and the visualization that the professor showed us in lecture so the design of the Dijkstra function is very influenced from these two things.

    -	Since we were given the bruteForceShortestPath function in our ma3, that was a great help for me and that function became my starting point when creating the Dijkstra function. 

    -	When looking at the power point, I noticed that there were three things, map that keeps track of the shortest distance for each city, map that shows the path to take to reach the shortest distance, and the priority queue to find the next city to go to. After noticing that, I also created those in my Dijkstra function:
            o	map<string, int> distances, string being the name of each city and int being the shortest distance to reach each city.
            o	map<string, bool> visited, which is used to keep track of the city name and if we have already visited that city, and the 
            o	priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> minPriorityQueue; A min-heap priority queue that stores the (distance, visited) pairs and selects the next closest unvisited city. 

    Step by step of how I created the Dijkstra function:
            1.	The first thing I did was create both map of the map distance and map visited and by using a for loop that loops through all the cities that will initialize each city’s shortest distance as INF and bool visited as false.

            2.	Then, I created a priority queue (min-heap) which allows the program to know the next closest unvisited city. Then, pushed the information for the first city which is the start city and set the distance as 0. (The distance of start -> start is 0)

            3.	Since we are going to loop and find the shortest distances for each city, I created a while loop that will loop until the priority queue became empty. 

            4.	How the Dijkstra function works in my function is by popping the top of the priority queue and find the distance to that city by getting the distance from that city’s neighbors and check if the distance using the neighboring city is shorter than the shortest distance that is saved in the map distances. If it is shorter, it will update the information, let the map visited for that city to be true and push it back to priority queue. At the end it will return the map distances

    -	Adjustment I made when using the Dijkstra function from MA3 for PA5.
            o	For the Dijkstra function in PA5, most things are the same as the what I originally had in ma3 except of one thing. In Ma3, there were vector<string> cities declared in the class Graph which contained all the cities, but in PA5 I didn’t create that but instead, created a map<string, vector<Edge>> adjList; in class Graph which contained the current city name and the edges. So I adjusted const string &city: city -> const auto &pair : adjList for the for loop so we can still loop for each cities and also did pair.first to get the city name from the adjList.

___________________________________________________________________________________________________________________________________________________________

Document and explain your merge strategy in your README and video.
    -	Priority Queue Merge function in my PA5 works by
    -	When it’s used. It is used when merging patient to another hospital’s queue. 
            1.	It has two heaps. Heap a and heap b. The first thing is does is check if one is empty. If a is empty, it will return b. If b is empty it will return a. 
            2.	Next, we are going to merge a and b by merging b become the child of a but before doing that we will check if the root of a is less than the root of b. If it is, it will swap a and b since the when merging max-heap, the greater root will be the parent of the other root.
            3.	After merging them, it will return a, the merged heap.
    -	This is how my merge works in my PA5.
