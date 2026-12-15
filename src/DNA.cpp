#include "DNA.hpp"
#include <cmath>
#include <random>
#include <iostream>
#include <cstdlib>







void Genetics::StringDNA::find_start_codons(){
	start_codon_locations.clear();
	all_comparison_info.clear();
	all_action_info.clear();
	bool was_start_codon = false;
	for (int i = 0; i < static_cast<int>(dna_strand.size()); i++){
		
		if (was_start_codon && dna_strand[i] == STARTCODON2){
			start_codon_locations.push_back(&dna_strand[i-1]);
		}
		was_start_codon = dna_strand[i] == STARTCODON1;
	}


	Codon* end_codon = &(*(dna_strand.end()));
	for (int i = 0; i < static_cast<int>(start_codon_locations.size()); i++){
		all_comparison_info.push_back(std::vector<ComparisonInfo>());
		Codon* start = start_codon_locations[i];
		Codon* start1 = start+1;

		if (start == end_codon || start1 == end_codon) break;

		
		Codon* start_comparison_codon = start1+1;
		
		
		while (all_codons_valid(start_comparison_codon, 5) && (*start_comparison_codon != FINISHCOMPCODON1 && *(start_comparison_codon+1) != FINISHCOMPCODON2) && (*(start_comparison_codon) == ENABLERCODON || *(start_comparison_codon) == DISABLERCODON)){
			ConcComparisonType comp_type = static_cast<ConcComparisonType>(*(start_comparison_codon+1)%num_comp_types);
			MoleculeType target_mol = static_cast<MoleculeType>(*(start_comparison_codon+2)%number_of_molecule_types);
			float mid_val = static_cast<float>(*(start_comparison_codon+3))/10.0f;
			float range = static_cast<float>(*(start_comparison_codon+4))/10.0f;
			
			all_comparison_info[i].push_back(ComparisonInfo{comp_type, target_mol, mid_val, range});

			start_comparison_codon = start_comparison_codon + 5;
		}
		if ((*start_comparison_codon == FINISHCOMPCODON1 && *(start_comparison_codon+1) == FINISHCOMPCODON2)){
			
		}else{

		}
		all_action_info.push_back(ActionInfo{static_cast<ActionType>(*(start_comparison_codon+2)%num_of_actions), std::vector<Codon>(), start_comparison_codon+2});
		for (int p = 0; p< num_of_action_params[static_cast<int>(all_action_info[i].action_type)]; p++){
			
			all_action_info[i].params.push_back(*(start_comparison_codon+3+p));
		}
		
		
		
	}

	
}
void Genetics::StringDNA::mutate_dna(){
	start_codon_locations.clear();
	recommended_start_codons.clear();
	for (int i = 0; i < static_cast<int>(dna_strand.size()-4); i++){// -4 because of stop codons
		
		if (static_cast<float>(rand()%1000)/1000.0 < .0005){
			//std::cout<<"CHANGE\n";
			dna_strand[i] = rand()%255;
		}
	}
	if (static_cast<float>(rand()%1000)/1000.0 < .04){
		if (static_cast<float>(rand()%1000)/1000.0 < .5){
			dna_strand.insert(dna_strand.begin()+static_cast<int>(rand()%(dna_strand.size()-4)), static_cast<Genetics::Codon>(rand()%255));
		}else{
			dna_strand.erase(dna_strand.begin()+static_cast<int>(rand()%(dna_strand.size()-4)));
		}
	}
	find_start_codons();
}
float Genetics::StringDNA::get_action_target_actual(ConcComparisonType comp_type, MoleculeType comp_mol_target, MoleculeConcentrations diff_conc, MoleculeConcentrations inside_conc, MoleculeConcentrations outside_conc){
	//find the value in the real world so that we can compare to the target value range
	float actual_value = 0;
	switch (comp_type){ // get value based on what type of comparison type it is (e.i. value from inside, outside or difference)
		case ConcComparisonType::INSIDE:
			actual_value = inside_conc[static_cast<int>(comp_mol_target)];
			break;
		case ConcComparisonType::OUTSIDE:
			actual_value = outside_conc[static_cast<int>(comp_mol_target)];
			break;
		case ConcComparisonType::DIFF:
			actual_value = diff_conc[static_cast<int>(comp_mol_target)];
			break;
		default:
			
			std::cout<<"Action comparison type is not either INSIDE, OUTSIDE, or DIFF; it is "<<static_cast<int>(comp_type)<<"\n";
			break;
	}
	return actual_value;
}
float Genetics::StringDNA::get_action_target_actual(Codon comp_type, Codon comp_mol_target, MoleculeConcentrations diff_conc, MoleculeConcentrations inside_conc, MoleculeConcentrations outside_conc){
	
	
	ConcComparisonType real_comp_type = static_cast<ConcComparisonType>(comp_type%num_comp_types);
	MoleculeType real_comp_mol_target = static_cast<MoleculeType>(comp_mol_target%number_of_molecule_types);
	return this->get_action_target_actual(real_comp_type, real_comp_mol_target, diff_conc, inside_conc, outside_conc);
	

}


void Genetics::StringDNA::simulate_step(MoleculeConcentrations inside_conc, MoleculeConcentrations outside_conc){

	MoleculeConcentrations diff_conc;
	for (int m = 0; m < number_of_molecule_types; m++){
		diff_conc[m] = outside_conc[m] - inside_conc[m];
	}

	recommended_start_codons.clear();
	start_recommended_action_codon.clear();
	for (int a = 0; a < get_num_start_codons(); a++){
		Genetics::Codon* start_codon = get_start_codon(a);
		ActionInfo* action_info = &all_action_info[a];

		
		
		
		
		for (int comp_i = 0; comp_i < static_cast<int>(all_comparison_info[a].size()); comp_i++){
			float current_val = get_action_target_actual(all_comparison_info[a][comp_i].comp_type, all_comparison_info[a][comp_i].target_mol, diff_conc, inside_conc, outside_conc);
			float target_val = all_comparison_info[a][comp_i].mid_val;
			float val_range = all_comparison_info[a][comp_i].range;
			if (current_val > target_val-val_range && current_val < target_val+val_range){
				start_recommended_action_codon.push_back(action_info->start_action_codon_loc);
			}

			
		}


	}

}

int Genetics::StringDNA::get_number_of_recommended_actions(){

	return start_recommended_action_codon.size();

}
Genetics::Codon* Genetics::StringDNA::get_start_codon(int target_start_codon){
	return start_codon_locations[target_start_codon];
}
Genetics::Codon* Genetics::StringDNA::get_recommended_action_string(int target_action){
	return start_recommended_action_codon[target_action];
}

int Genetics::StringDNA::get_dna_length() const{
	return dna_strand.size();
}

int Genetics::StringDNA::get_num_start_codons(){
	return start_codon_locations.size();
}

Genetics::Codon Genetics::StringDNA::get_codon_val(int target_codon_idx) const{
	return dna_strand[target_codon_idx];
}

Genetics::StringDNA::StringDNA(){
	
	/*dna_strand = {6, 200, 34, //just fiiller
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::PLANTAESE), 0, 200, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::SPLIT), static_cast<int>(ActionLocation::INSIDE),
	230, 134, 32, 34,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::SUGAR), 80, 20, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::SUGAR_TO_ATP), static_cast<int>(ActionLocation::INSIDE),
	54, 71,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::SUGAR), 60, 20, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::TRANSPORT_MOL), static_cast<int>(MoleculeType::CO2), 2, static_cast<int>(ActionLocation::OUTSIDE), static_cast<int>(ActionLocation::INSIDE),
	84, 34, 20, 100,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::CO2), 80, 80, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::RUN_MAKE_CHLOROPLAST),
	29, 223, 0, 3, 4, 9, 2,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::SUGAR), 60, 50, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::TRANSPORT_MOL), static_cast<int>(MoleculeType::NITROGEN), 1, static_cast<int>(ActionLocation::OUTSIDE), static_cast<int>(ActionLocation::INSIDE),
	STOPCODON1, STOPCODON2, STOPCODON1, STOPCODON2
	};*/
	/*dna_strand = {6, 200, 34, //just fiiller
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::PLANTAESE), 0, 200, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::SPLIT), static_cast<int>(ActionLocation::INSIDE),
	230, 134, 32, 34,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::SUGAR), 80, 20, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::SUGAR_TO_ATP), static_cast<int>(ActionLocation::INSIDE),
	54, 71,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::OXYGEN), 60, 20, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::TRANSPORT_MOL), static_cast<int>(MoleculeType::OXYGEN), 2, static_cast<int>(ActionLocation::OUTSIDE), static_cast<int>(ActionLocation::INSIDE),
	84, 34, 20, 100,
	49, 39, 20, 1, 0, 243, 94, 71, 4, 2,
	29, 223, 0, 3, 4, 9, 2,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::SUGAR), 60, 50, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::TRANSPORT_MOL), static_cast<int>(MoleculeType::SUGAR), 1, static_cast<int>(ActionLocation::OUTSIDE), static_cast<int>(ActionLocation::INSIDE),
	STOPCODON1, STOPCODON2, STOPCODON1, STOPCODON2
	};*/
	dna_strand = {6, 200, 34, //just fiiller
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::PLANTAESE), 0, 200, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::SPLIT), static_cast<int>(ActionLocation::INSIDE),
	230, 134, 32, 34,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::SUGAR), 80, 85, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::SUGAR_TO_ATP), static_cast<int>(ActionLocation::INSIDE),
	54, 71,
	
	29, 23, 22,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::OXYGEN), 60, 65, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::TRANSPORT_MOL), static_cast<int>(MoleculeType::OXYGEN), 2, static_cast<int>(ActionLocation::OUTSIDE), static_cast<int>(ActionLocation::INSIDE),
	84, 34, 20, 100,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::PLANTAESE), 50, 55, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::TRANSPORT_MOL), static_cast<int>(MoleculeType::CO2), 1, static_cast<int>(ActionLocation::INSIDE), static_cast<int>(ActionLocation::OUTSIDE),
	49, 39, 20, 1, 0, 243, 94, 71, 4, 2,
	29, 223, 0, 3, 4, 9, 2,
	STARTCODON1, STARTCODON2, ENABLERCODON, static_cast<int>(ConcComparisonType::INSIDE), static_cast<int>(MoleculeType::PLANTAESE), 50, 55, FINISHCOMPCODON1, FINISHCOMPCODON2, static_cast<int>(ActionType::TRANSPORT_MOL), static_cast<int>(MoleculeType::SUGAR), 1, static_cast<int>(ActionLocation::OUTSIDE), static_cast<int>(ActionLocation::INSIDE),

	STOPCODON1, STOPCODON2, STOPCODON1, STOPCODON2
	};

	find_start_codons();
	
}
Genetics::StringDNA::StringDNA(const StringDNA& parent_dna, bool should_mutate){
	dna_strand.resize(parent_dna.get_dna_length());

	for (int i = 0; i < static_cast<int>(dna_strand.size()); i++){
		dna_strand[i] = parent_dna.get_codon_val(i);
	}
	find_start_codons();
}



float Genetics::genetic_difference(StringDNA* dna1, StringDNA* dna2){

	int compare_size = std::min(dna1->get_dna_length(), dna2->get_dna_length());
	int biggest_size = std::max(dna1->get_dna_length(), dna2->get_dna_length());//used to average right before returning
	float same = 0.0;

	for (int i = 0; i < compare_size; i++){
		if (dna1->get_codon_val(i) == dna2->get_codon_val(i)){

			same+=1;
		}
	}
	//std::cout<<same<<"\n";
	return same/static_cast<float>(biggest_size);

}

bool Genetics::all_codons_valid(Codon* first_codon, int check_length){
	
	for (int i= 0; i < check_length-4; i++){
		if (*(first_codon) == STARTCODON1 && *(first_codon+1) == STARTCODON2 && *(first_codon+2) == STARTCODON1 && *(first_codon+3) == STARTCODON2){
			return false;
		}
		first_codon++;
	}
	return true;
}

void Genetics::save_dna(Genetics::Codon* codons, int dna_length, std::string file_name){
	
	std::ofstream outFile("../save/dna/"+file_name+".bin", std::ios::binary);
	if (!outFile) {
        std::cerr << "Failed to create file.\n";
        return;
    }

	outFile.write(reinterpret_cast<const char*>(&dna_length), sizeof(int));
	outFile.write(reinterpret_cast<const char*>(codons), sizeof(Genetics::Codon)*dna_length);
	outFile.close();
}
void Genetics::load_dna(std::string file_name, std::vector<Genetics::Codon>* dna_strand){
	std::ifstream inFile("../save/dna/"+file_name+".bin", std::ios::binary);

    if (!inFile.is_open()) {
        std::cerr << "Error opening file for reading.\n";
        return;
    }
	dna_strand->clear();
	int dna_length;
    inFile.read(reinterpret_cast<char*>(&dna_length), sizeof(int));
	std::cout<<dna_length<<"\n";
	dna_strand->resize(dna_length);
	inFile.read(reinterpret_cast<char*>(dna_strand->data()), sizeof(Genetics::Codon)*dna_length);
    

    inFile.close();
}
