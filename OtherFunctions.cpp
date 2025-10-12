#include "OtherFunctions.hpp"
#include "avl_map.hpp"
#include "uscity.hpp"

#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;

using std::getline;

// THis function will parse through the file and insert the informations for each map and list
void OtherFunctions::parse(ifstream& file, avl_map<int, uscity>& avlMap, map<int, uscity>& map, list<int>& zipList){
	string currentLine;
	// Skipping the headder line
	getline(file,currentLine);

    // We are going through the file and inserting the data into each maps and list
	while (getline(file,currentLine)) {
		uscity uscity; 
		string zipS;
		int zipI;

		//seprating the data into name and score
		std::stringstream ss(currentLine);
		//getting the name until the comma, ignore the comma, we don't need that
		getline(ss, zipS, ',');
		// Discarding the quotes around the zip
		zipS = zipS.substr(1, zipS.size()-2); 
		// Making the string into int
		zipI = stoi(zipS);
		
		// using temp to hold the information before putting the information into uscity
		// seprating each data:
		// For lat
		getline(ss, uscity.lat, ',');
		// For lng
		getline(ss, uscity.lng, ',');
		// For city
		getline(ss, uscity.city, ',');
		// For state_id
		getline(ss, uscity.state_Id, ',');
		// For state_name
		getline(ss, uscity.state_Name, ',');
		// For zcta
		getline(ss, uscity.zcta, ',');
		// For parent_zcta
		getline(ss, uscity.parent_Zcta, ',');
		// For population
		getline(ss, uscity.population, ',');
		// For density
		getline(ss, uscity.density, ',');
		// For county_fips
		getline(ss, uscity.county_Fips, ',');
		// For county_name
		getline(ss, uscity.county_Name, ',');
		// For county_weights
		getline(ss, uscity.county_Weights, '}');
		uscity.county_Weights = uscity.county_Weights + "}\",\"";
		// For county_name_all
		string drop;
		getline(ss, drop, ',');
		getline(ss, uscity.county_Names_All, ',');
		// For county_fips_all
		getline(ss, uscity.county_Fips_All, ',');
		// For imprecise
		getline(ss, uscity.imprecise, ',');
		// For military
		getline(ss, uscity.military, ',');
		// For timezone
		getline(ss, uscity.timezone);

		// After all the informations are seprated, put these information into each map and list
		avlMap.insert(zipI,uscity);
		map[zipI] = uscity;
		zipList.push_back(zipI);
	}
	// once we are done loading the player data into each map and list we will return
	return;
}

// This function will randomly choose 1000+ zips from the zipList and add them into randomZipList
void OtherFunctions::randomZips(list<int>& randomZipList, list<int>& zipList){
	//To make the random number be randomly generated each time
    srand(static_cast<unsigned int>(time(0)));

	//Making it into a vector so we can have more easy access
	vector<int> zipVector(zipList.begin(), zipList.end());
	// We will save the random indexs here
	vector<int> randomIndex(5000);

	// We will loop until we have 1100 random zips
	// Since we need 1000+ we will get 5000 zips so it's more than 1000 zips
	int index = 0;
	while (index < 5000){
		// get a random number
		int randomNum = rand() % zipList.size();

		//check if that index has already been used
		// If yes, find a new index. If not add it to randomziplist
		int temp = 0;
		while(temp <= index){
			//If duplicate, get another random number 
			if(randomNum == randomIndex[temp]){
				randomNum = rand() % zipVector.size();
			}else{
				//If no duplicate, add it to the random index vector
				randomIndex[index] = randomNum;
				// from that random index number, save that zip number into a list
				temp++; 
			}
		}	
		// add the zip to the list
		randomZipList.push_back(zipVector[randomNum]);	
		// increawse index
		index++;
	}

}

// COmpare the lookup function between avl_map and std::map and find the elapse time for each and print out the outcome
void OtherFunctions::benchmarkLookup(avl_map<int, uscity>& avl_map, std::map<int, uscity>& map, const std::list<int>& randomZipList){
	// Use a for-loop to perform lookup operations in avl_map for the selected ZIP codes and compute elapsed time
	// Make a copy of the randomZipList
	list<int> zipList_avl = randomZipList;
	// Get the current time so later we can get the total time
	auto startTime_avl = high_resolution_clock::now();
	// Using forloop and find for the selected ZIP codes
	for(int i = 0; i < zipList_avl.size(); i++){
		// Get the zip value from the front
		int currentZip = zipList_avl.front();
		// After getting the zip value, pop it so we won't use it again
		zipList_avl.pop_front();
		// Find that zip
		auto temp = avl_map.find(currentZip);
	}
	// Get the end time for the 1000+ zip lookup
	auto endTime_avl = high_resolution_clock::now();
	//Get the total time it took to do the look up by doing final-initial time
	auto totalTime_avl = duration_cast<microseconds>(endTime_avl - startTime_avl).count();


	// Use a for-loop to perform lookup operations in std::map for the selected ZIP codes and compute elapsed time.
	// Make a copy of the randomZipList
	list<int> zipList_map = randomZipList;
	// Get the current time so later we can get the total time
	auto startTime_map = high_resolution_clock::now();
	// Using forloop and find for the selected ZIP codes
	for(int i = 0; i < zipList_map.size(); i++){
		// Get the zip value from the front
		int currentZip = zipList_map.front();
		// After getting the zip value, pop it so we won't use it again
		zipList_map.pop_front();
		// Find that zip
		auto temp = map.find(currentZip);
	}
	// Get the end time for the 1000+ zip lookup
	auto endTime_map = high_resolution_clock::now();
	//Get the total time it took to do the look up by doing final-initial time
	auto totalTime_map = duration_cast<microseconds>(endTime_map - startTime_map).count();


	//Print the elapsed time of both lookup operations for comparison.
	std::cout << "The elapsed time to perform lookup operations in avl_map for the selected ZIP codes is: " << totalTime_avl <<" microseconds\n" << std::endl; 
	std::cout << "The elapsed time to perform lookup operations in map for the selected ZIP codes is: " << totalTime_map <<" microseconds\n" << std::endl; 

	//Print which one was faster by x%
	double percent;
	if(totalTime_avl>totalTime_map){	// If the avl_map time is greater
		// Calculate the difference
		percent = ((double(totalTime_avl) - totalTime_map) / totalTime_avl) * 100;
		cout<< "map is faster than avl_map by:\n"<< percent << "%\n"<<endl;

	}else if(totalTime_avl<totalTime_map){	// If the std::map time is greater
		// Calculate the difference
		percent = ((double(totalTime_map) - totalTime_avl) / totalTime_map) * 100;
		cout<< "avl_map is faster than map by:\n"<< percent << "%\n"<<endl;

	}else{	// If the time is same
		cout<< "They have the same elapsed time\n"<<endl;
	}
}

// Allow the user to insert a new node
void OtherFunctions::userInsert(avl_map<int, uscity>& avl_map){
	uscity uscity;
	// variables
	int zipUser;
    string zipString;
	char leftover;

	// Asking the user for the zip code
	cout << "Inserting an information into the avl_map\n" << endl;
    cout << "Type the Zip code for your insertion\n"<< endl;
    
	while(true){
		// Save user input
		cin >> zipString;
		stringstream ss(zipString);

		if(ss >> zipUser && !(ss >> leftover)){
			//If the user input a valid answer
			break;
		}else{
			// If they enter am invalid answer, ask them to re-enter
			cout << "Invalid input. Please re-inter your input as int value\n" << endl;
		}
	}

    //Check if the user intered an int value or not
	std::stringstream ss(zipString);
	// If they didn't insert an integer, loop until a valid input
    while(!(ss >> zipUser && !(ss >> leftover))){
		// Ask them to input again
		cout << "Invalid input. Please input a integer value\n"<< endl;
		zipString = "";
		leftover = '\0';
		cin >> zipString;
	}

	// If they did insert an integer, ask for the other informations
	// For lat
	cout << "What do you want you lat to be?\n"<< endl;
	cin >> uscity.lat;
	// For lng
	cout << "What do you want you lng to be?\n"<< endl;
	cin >> uscity.lng;
	// For city
	cout << "What do you want you city to be?\n"<< endl;
	cin >> uscity.city;
	// For state_id
	cout << "What do you want you state_id to be?\n"<< endl;
	cin >> uscity.state_Id;
	// For state_name
	cout << "What do you want you state_name to be?\n"<< endl;
	cin >> uscity.state_Name;
	// For zcta
	cout << "What do you want you zcta to be?\n"<< endl;
	cin >> uscity.zcta;
	// For parent_zcta
	cout << "What do you want you parent_zcta to be?\n"<< endl;
	cin >> uscity.parent_Zcta;
	// For population
	cout << "What do you want you population to be?\n"<< endl;
	cin >> uscity.population;
	// For density
	cout << "What do you want you density to be?\n"<< endl;
	cin >> uscity.density;
	// For county_fips
	cout << "What do you want you county_fips to be?\n"<< endl;
	cin >> uscity.county_Fips;
	// For county_name
	cout << "What do you want you county_name to be?\n"<< endl;
	cin >> uscity.county_Name;
	// For county_weights
	cout << "What do you want you county_weights to be?\n"<< endl;
	cin >> uscity.county_Weights;
	// For county_name_all
	cout << "What do you want you county_name_all to be?\n"<< endl;
	cin >> uscity.county_Names_All;
	// For county_fips_all
	cout << "What do you want you county_fips_all to be?\n"<< endl;
	cin >> uscity.county_Fips_All;
	// For imprecise
	cout << "What do you want you imprecise to be?\n"<< endl;
	cin >> uscity.imprecise;
	// For military
	cout << "What do you want you military to be?\n"<< endl;
	cin >> uscity.military;
	// For timezone
	cout << "What do you want you timezone to be?\n"<< endl;
	cin >> uscity.timezone;

	// After getting all the information, do the insert function
	avl_map.insert(zipUser,uscity);
}

// Allow the user to erase a node by zip code
void OtherFunctions::userErase(avl_map<int, uscity>& avl_map){
	// variables
	int zipUser;
	string zipString;
	string leftover; 

	// Asking the user for a zip code
	cout << "Erasing a node with the corresponding zip code\n" << endl;
    cout << "Type the Zip code for your insertion\n"<< endl;

	while(true){
		// Save user input
		cin >> zipString;
		stringstream ss(zipString);

		if(ss >> zipUser && !(ss >> leftover)){
			//If the user input a valid answer
			break;
		}else{
			// If they enter am invalid answer, ask them to re-enter
			cout << "Invalid input. Please re-inter your input as int value\n" << endl;
		}
	}

	// If the input is a valid value, start the erase!
	avl_map.erase(zipUser);
}
    
// Allow the user to find the node by zip code
void OtherFunctions::userFind(avl_map<int, uscity>& avl_map){
	int zipUser;
	string zipString;
	string leftover; 

	//Asking the user for the zip code
	cout << "Finding a node with the corresponding zip code\n" << endl;
    cout << "Type the Zip code for your insertion\n"<< endl;

    while(true){
		// Save user input
		cin >> zipString;
		stringstream ss(zipString);

		if(ss >> zipUser && !(ss >> leftover)){
			//If the user input a valid answer
			break;
		}else{
			// If they enter am invalid answer, ask them to re-enter
			cout << "Invalid input. Please re-inter your input as int value\n" << endl;
		}
	}

	// If the input is a valid value, start the erase!
	auto temp = avl_map.find(zipUser);
	if(temp == nullptr){
		cout << "Couldn't find the node" << endl;
	}else{
		cout << "Found the node!" << endl;
	}
}