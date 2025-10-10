#include "ParseInfo.hpp"
// THis function will parse through the file and insert the informations for each map and list
template<typename Key, typename Value>
void parse(ifstream& file, avl_map<int, uscity>& avlMap, map<int, uscity>& map, list<int>& zipList){
	uscity uscity; 
	string zipS;
	int zipI;
	string currentLine;
	// Skipping the headder line
	getline(file,currentLine);

    // We are going through the file and inserting the data into each maps and list
	while (getline(file,currentLine)) {
		//seprating the data into name and score
		std::stringstream ss(currentLine);
		//getting the name until the comma, ignore the comma, we don't need that
		getline(ss, zipS, ',');
		// Discarding the quotes around the zip
		zipS = stripQuotes(zipS); 
		// Making the string into int
		zipI = stoi(zipS);
		
		// using temp to hold the information before putting the information into uscity
		// seprating each data:
		// For lat
		getline(ss, uscity.lat, ",");
		// For lng
		getline(ss, uscity.lng, ",");
		// For city
		getline(ss, uscity.city, ",");
		// For state_id
		getline(ss, uscity.state_Id, ",");
		// For state_name
		getline(ss, uscity.state_Name, ",");
		// For zcta
		getline(ss, uscity.zcta, ",");
		// For parent_zcta
		getline(ss, uscity.parent_Zcta, ",");
		// For population
		getline(ss, uscity.population, ",");
		// For density
		getline(ss, uscity.density, ",");
		// For county_fips
		getline(ss, uscity.county_Fips, ",");
		// For county_name
		getline(ss, uscity.county_Name, ",");
		// For county_weights
		getline(ss, uscity.county_Weights, ",");
		// For county_name_all
		getline(ss, uscity.county_Names_All, ",");
		// For county_fips_all
		getline(ss, uscity.county_Fips_All, ",");
		// For imprecise
		getline(ss, uscity.imprecise, ",");
		// For military
		getline(ss, uscity.military, ",");
		// For timezone
		getline(ss, uscity.timezone, ",");

		// After all the informations are seprated, put these information into each map and list
		avlMap.insert(zipI,uscity);
		map[zipI] = uscity;
		zipList.push_back(zipI);
	}
	// once we are done loading the player data into each map and list we will return
	return;
}

