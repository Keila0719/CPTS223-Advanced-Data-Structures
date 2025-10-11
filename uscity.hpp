#pragma once

#include <string>
using std::string;

class uscity{
public:
    // datas that is in the uscity
    string lat;
    string lng;
    string city;
    string state_Id;
    string state_Name;
    string zcta;
    string parent_Zcta;
    string population;
    string density;
    string county_Fips;
    string county_Name;
    string county_Weights;
    string county_Names_All;
    string county_Fips_All;
    string imprecise;
    string military;
    string timezone;

    uscity() = default;
    uscity(string newLat, string newLng, string newCity, string newState_Id, string newState_Name, string newZcta, string newParent_Zcta, 
            string newPopulation, string newDensity, string newCounty_Fips, string newCounty_Name, string newCounty_Weights, 
            string newCounty_Names_All, string newCounty_Fips_All, string newImprecise, string newMilitary, string newTimezone) :
            lat(newLat), lng(newLng), city(newCity), state_Id(newState_Id), state_Name(newState_Name), zcta(newZcta), parent_Zcta(newParent_Zcta),
            population(newPopulation), density(newDensity), county_Fips(newCounty_Fips), county_Name(newCounty_Name), county_Weights(newCounty_Weights),
            county_Names_All(newCounty_Names_All), county_Fips_All(newCounty_Fips_All), imprecise(newImprecise), military(newMilitary), timezone(newTimezone){}
};