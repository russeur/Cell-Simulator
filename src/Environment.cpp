
#include "Environment.hpp"

int Environment::get_tile_from_pos(Position2D pos){
	int x_idx = std::floor(pos.x / (float)square_size);
	int y_idx = std::floor(pos.y / (float)square_size);
	
	if (x_idx < 0 || x_idx >= world_dim || y_idx < 0 || y_idx >= world_dim) return 0;
	
	return x_idx + (y_idx * world_dim);
	
}
Position2D Environment::get_pos_from_tile(int tile_pos){

	return Position2D{static_cast<GLfloat>((tile_pos%world_dim)*square_size)+static_cast<GLfloat>(square_size)/2.0, static_cast<GLfloat>((tile_pos/world_dim)*square_size)+static_cast<GLfloat>(square_size)/2.0};

}

MoleculeConcentrations Environment::sample_tile(int tile_pos){
	MoleculeConcentrations record;
	for (int c = 0; c < number_of_molecule_types; c++){
		record[c] = concentrations[c*world_dim*world_dim+tile_pos];
	}
	
	return record;
}
Position2D Environment::get_gradient_decent(Position2D pos, MoleculeType m_type){
	Position2D diff;
	int tile_pos = get_tile_from_pos(pos);

	if (pos.x > square_size){
		//normal check, check using current tile and tile left
		diff.x = sample_tile(tile_pos)[static_cast<int>(m_type)] - sample_tile(tile_pos-1)[static_cast<int>(m_type)];
	}else{
		//check right instead
		diff.x = sample_tile(tile_pos)[static_cast<int>(m_type)] - sample_tile(tile_pos+1)[static_cast<int>(m_type)];
	}

	if (pos.y > square_size){
		//normal check, check using current tile and tile up
		diff.y = sample_tile(tile_pos)[static_cast<int>(m_type)] - sample_tile(tile_pos-world_dim)[static_cast<int>(m_type)];
	}else{
		//check down instead
		diff.y = sample_tile(tile_pos)[static_cast<int>(m_type)] - sample_tile(tile_pos+world_dim)[static_cast<int>(m_type)];
	}

	float length = std::sqrt(diff.x*diff.x+diff.y*diff.y);
	if (length == 0.0) return {0, 0};
	Position2D normilized_diff = {diff.x/length, diff.y/length};
	return normilized_diff;

}

MoleculeConcentrations Environment::sample_pos(Position2D pos){
	
	return sample_tile(get_tile_from_pos(pos));
	
}



void Environment::add_molecule_to_pos(Position2D pos, MoleculeType m_type, float amount){
	
	concentrations[static_cast<int>(m_type)*world_dim*world_dim+get_tile_from_pos(pos)] += amount;
	
	
	
}

void Environment::add_molecules_to_pos(Position2D pos, MoleculeConcentrations amounts){
	
	int tile_idx = get_tile_from_pos(pos);
	
	for (int c = 0; c < number_of_molecule_types; c++){
		
		concentrations[c*world_dim*world_dim+tile_idx] += amounts[c];
		
	}
	
}

float Environment::get_max_pos(){
	
	return static_cast<float>(world_dim * square_size);
	
}

float Environment::get_sum_conc(MoleculeType mol_type){
	double* start = (concentrations+static_cast<int>(mol_type)*world_dim*world_dim);
	double sum = 0.0;
	for (int i = 0; i < world_dim*world_dim; i++){
		
		sum+= *start;
		start++;
	}
	return sum;
}


void Environment::set_all_concentrations(MoleculeConcentrations new_conc){
	
	for (int c = 0; c < number_of_molecule_types; c++){
		
		for (int i = 0; i< world_dim*world_dim; i++){
			concentrations[c*world_dim*world_dim+i] = new_conc[c];
		}
		
		
	}
	
}

Environment::Environment(){
	
	for (int i = 0; i < world_dim*world_dim; i++){
		concentrations[number_of_molecule_types*world_dim*world_dim + i] = 0;

	}
	
	set_all_concentrations(MoleculeConcentrations{0.0, 0.0, 0.0, 0.0, 0.0});
	
}













































































































//Rusty stinks like a big poo poo