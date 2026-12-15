
#pragma once
#include <array>

constexpr int number_of_molecule_types = 9;

enum class MoleculeType{
	SUGAR, //0
	ATP, //1
	NITROGEN, //2
 	ACID,  //3
	OXYGEN, //4
	CO2,  //5
	LIGHT_INDICATOR,
	PLANTAESE,
	RUBISCO
};
constexpr const char* mol_name[number_of_molecule_types] = {"SUGAR",
					 "ATP",
	                 "NITROGEN",
	                 "ACID",
	                 "OXYGEN",
					 "CO2",
	                 "LIGHT_INDICATOR",
					 "PLANTEASE",
					 "RUBISCO" 
	
};


using MoleculeConcentrations = std::array<float, number_of_molecule_types>;

constexpr int num_comp_types = 3;
enum class ConcComparisonType{
	INSIDE, 
	OUTSIDE,
	DIFF // outside-inside
};
