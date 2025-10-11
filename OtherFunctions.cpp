#include "OtherFunctions.hpp"
#include "avl_map.hpp"
#include "uscity.hpp"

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
	vector<int> randomIndex(1100);

	// We will loop until we have 1100 random zips
	// Since we need 1000+ we will get 1100 zips so it's more than 1000 zips
	int index = 0;
	while (index < 1100){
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
		randomZipList.push_back(zipVector[randomNum]);	
		index++;
	}

}

void OtherFunctions::compareFind(avl_map<int, uscity>& avl_map, std::map<int, uscity>& map, const std::list<int>& randomZipList){
	
	// Make a copy of the randomZipList
	list<int> zipList_avl = randomZipList;
	// It will get the current time so later we can get the total time
	auto startTime_avl = high_resolution_clock::now();
	// Lookup for avl_map. we will loop until we went through the full randomZipList
	while(!zipList_avl.empty()){
		int currentZip = zipList_avl.front();
		zipList_avl.pop_front();
		//auto temp = avl_map.find(currentZip);
		//avl_map.insert(currentZip, temp->value);
	}
	// Get the time it ended to do the 1000+ zip lookup
	auto endTime_avl = high_resolution_clock::now();
	//Get the total time it took to do the look up by doing final-initial time
	auto totalTime_avl = duration_cast<microseconds>(endTime_avl - startTime_avl).count();

}
