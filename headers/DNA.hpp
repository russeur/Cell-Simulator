#pragma once  
#include <vector>
#include "Molecules.hpp"
#include <cstdint>
#include <fstream>
#include <string>


constexpr int num_of_cell_types = 3; // excludes NONE cell
enum class CellType{
	NONE,
	EATER,
	PLANT,
	FLAGELLA
	
};

constexpr int num_of_actions = 10;
enum class ActionType{
	TRANSPORT_MOL,
	RUN_MAKE_CHEMOTAXIS, 
	SPLIT, 
	ATP_TO_FLAGELLA,
	MAKE_PLANTAESE,
	SUGAR_TO_ATP,
	RUN_ADHERE,
	RUN_MAKE_CHLOROPLAST,
	RUN_MAKE_MITOCONDRIA,
	RUN_AMMONIFICATION
};
constexpr const char* action_name[num_of_actions] = {
	"TRANSPORT_MOL",
	"RUN_MAKE_CHEMOTAXIS",
	"SPLIT",
	"ATP_TO_FLAGELLA",
	"MAKE_PLANTAESE",
	"SUGAR_TO_ATP",
	"RUN_ADHERE",
	"RUN_MAKE_CHLOROPLAST",
	"RUN_MAKE_MITOCONDRIA",
	"RUN_AMMONIFICATION"
};
constexpr const int num_of_action_params[num_of_actions] = {
	4,
	0,
	0,
	0,
	1,
	1,
	0,
	0,
	0,
	1
};

constexpr int num_of_action_locations = 3; // only ever 3 valid locations, NONE does not count
enum class ActionLocation{
	INSIDE,
	OUTSIDE,
	ATTACHED, // outputs action inside of other cells
	NONE // the action does not involve doing it at a location
};
constexpr const char* action_location_name[num_of_action_locations+1] = {
	"INSIDE",
	"OUTSIDE",
	"ATTACHED",
	"NONE"
	
	
};
struct ComparisonInfo{
	ConcComparisonType comp_type;
	MoleculeType target_mol;
	float mid_val;
	float range;
};
namespace Genetics{
	typedef uint8_t Codon; //0-255
};

struct ActionInfo{
	ActionType action_type;
	std::vector<Genetics::Codon> params; 
	Genetics::Codon* start_action_codon_loc;
};


namespace Genetics{
	


	


	
	typedef uint8_t Codon; //0-255
	constexpr Codon STARTCODON1 = 0;//if goes from STARTCODON1, then goes to STARTCODON2 as next thing, then its a start codon
	constexpr Codon STARTCODON2 = 1;
	constexpr Codon STOPCODON1 = 2;
	constexpr Codon STOPCODON2 = 3;
	constexpr Codon ENABLERCODON = 4; // codon to specify if the comparison type is to enable or disable a actionn
	constexpr Codon DISABLERCODON = 5;
	constexpr Codon FINISHCOMPCODON1 = 6;
	constexpr Codon FINISHCOMPCODON2 = 7;
	
	class StringDNA{
		protected:
		
		std::vector<Codon*> start_codon_locations;
		std::vector<int> recommended_start_codons; //list of start codons that will run this frame
		std::vector<Codon*> start_recommended_action_codon;
		
		
		
		
		

		

		public:
		std::vector<Codon> dna_strand;
		//TODO move these 2 variables to private/protected and add getter functions
		std::vector<std::vector<ComparisonInfo>> all_comparison_info; //first vector is in same order as start_codon_locations, second vector is list of all comparisons used for this
		std::vector<ActionInfo> all_action_info; ////first vector is in same order as start_codon_locations, containes info on each action
		
		float get_action_target_actual(ConcComparisonType comp_type, MoleculeType comp_mol_target, MoleculeConcentrations diff_conc, MoleculeConcentrations inside_conc, MoleculeConcentrations outside_conc);
		float get_action_target_actual(Codon comp_type, Codon comp_mol_target, MoleculeConcentrations diff_conc, MoleculeConcentrations inside_conc, MoleculeConcentrations outside_conc);
		

		void mutate_dna();//mutates the dna_strand, intended to run sometimes, like when replicating

		void simulate_step(MoleculeConcentrations inside_conc, MoleculeConcentrations outside_conc);
		void find_start_codons();//fills in the start_codon_locations with codon locations

		int get_number_of_recommended_actions();
		Codon* get_start_codon(int target_action);
		Codon* get_recommended_action_string(int target_action);

		int get_dna_length() const;
		int get_num_start_codons();
		

		Codon get_codon_val(int target_codon_idx) const;

		

		StringDNA();
		StringDNA(const StringDNA&, bool should_mutate);
		

	};

	float genetic_difference(StringDNA*, StringDNA*);

	bool all_codons_valid(Codon* first_codon, int check_length);//chacks for stop codons, which indidcate that if you use them then undefined behavior can occur

	void save_dna(Genetics::Codon* codons, int dna_length, std::string file_name);
	void load_dna(std::string file_name, std::vector<Genetics::Codon>* dna_strand);

};



