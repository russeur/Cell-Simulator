#include "Cell.hpp"
#include "CellManager.hpp"
#include "AdhesionConnection.hpp"



void Cell::run_chlorophyll(){
	inside_concentrations[static_cast<int>(MoleculeType::ATP)] -= env->sample_pos(pos)[static_cast<int>(MoleculeType::PLANTAESE)];
	env->add_molecule_to_pos(pos, MoleculeType::SUGAR, .9 * env->sample_pos(pos)[static_cast<int>(MoleculeType::PLANTAESE)]);
	env->add_molecule_to_pos(pos, MoleculeType::PLANTAESE, -env->sample_pos(pos)[static_cast<int>(MoleculeType::PLANTAESE)]);
	if (pos.y > env->square_size*2 && pos.y <  env->square_size*(env->world_dim-2)) return;
	//std::cout<<"start plant/n";
	if (inside_concentrations[static_cast<int>(MoleculeType::CO2)] * num_chlorophyll <= plant_cell_efficiency*10*cell_effiency) return;
	float mag = 5 * inside_concentrations[static_cast<int>(MoleculeType::CO2)] * (1.0-(percent_covered)) * num_chlorophyll;
	//std::cout<< mag<<"mag\n";
	
	if (mag <= 0) return;
	inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] += plant_cell_efficiency*mag*cell_effiency;
	inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] += plant_cell_efficiency*mag*cell_effiency*.1;
	inside_concentrations[static_cast<int>(MoleculeType::CO2)] -= plant_cell_efficiency*mag*cell_effiency*.1;

}
void Cell::run_eater_type(){
	if (env->sample_pos(pos)[static_cast<int>(MoleculeType::SUGAR)] > 0){
		
	
		env->add_molecule_to_pos(pos, MoleculeType::SUGAR, -plant_cell_efficiency*10);
		inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] += plant_cell_efficiency*10;
	}
	
	if (env->sample_pos(pos)[static_cast<int>(MoleculeType::ATP)] > 0){
		env->add_molecule_to_pos(pos, MoleculeType::ATP, -plant_cell_efficiency*10);
		inside_concentrations[static_cast<int>(MoleculeType::ATP)] += plant_cell_efficiency*10 * .9;
	}
	
}
void Cell::run_flagella_type(){
	
	
	
}

void Cell::split(){
	
	if (inside_concentrations[1] - all_dna.get_dna_length() * .1 < 5.0*2.0)return;
	inside_concentrations[1] -= all_dna.get_dna_length() * .1;
	
	for (int i = 0; i< number_of_molecule_types; i++){
		inside_concentrations[i] /=2.0;
	}
	
	
	
	for (int i = 0; i < static_cast<int>(stuck_cells.size()); i++){
		
		stuck_cells[i]->disconnect_connection();
		notify_remove_connection(0);
	}
	stuck_cells.clear();
	
	cell_type = CellType::NONE;
	
	
	
	mass = inside_concentrations[static_cast<int>(MoleculeType::ATP)];
	size = sqrt(mass/M_PI) * 10;
	
	pos.x += size;
	
	
	
	
	
	Cell* child = cell_manager->add_cell(pos + Position2D{-2*size, 0}, vel, inside_concentrations, all_dna, specie_parent_index);
	child->num_chlorophyll = num_chlorophyll/2;
	this->num_chlorophyll/=2;
	for (int i = static_cast<int>(organs.size())-1; i >= 0; i--){
		if (i%2 == 0){
			child->organs.push_back(organs[i]);
			this->organs[i]->parent = child;
			if (this->organs[i]->organ_type == OrganType::CHLOROPLASTS){
				num_chlorophyll--;
			}else if(this->organs[i]->organ_type == OrganType::MITOCONDRIA){
				num_mitochondria--;
			}	
			this->organs.erase(organs.begin()+i);
			
		}
	}
	
	all_dna.mutate_dna();
	
	
	
	cell_manager->all_specie_info[specie_parent_index].population--;
	cell_manager->check_for_new_species(this);
	
}
void Cell::run_transport_molecule(Genetics::Codon* params){
	if (!Genetics::all_codons_valid(params, 4)) return;
	MoleculeType mol_type = static_cast<MoleculeType>((*params)%number_of_molecule_types);
	float amount = static_cast<float>(*(params+1))/255.0;
	ActionLocation source = static_cast<ActionLocation>(*(params+2)%num_of_action_locations);
	ActionLocation destination = static_cast<ActionLocation>(*(params+3)%num_of_action_locations);

	if (destination == ActionLocation::ATTACHED && this->stuck_cells.size() == 0){
		return;
	}

	float success_take = 0.0;
	switch (source)
	{
	case ActionLocation::INSIDE:
		success_take = std::min(std::max(0.0f, inside_concentrations[static_cast<int>(mol_type)]), amount);
		inside_concentrations[static_cast<int>(mol_type)] -= success_take;
		break;
	case ActionLocation::OUTSIDE:
		success_take = std::min(std::max(0.0f, env->sample_pos(pos)[static_cast<int>(mol_type)]), amount);
		env->add_molecule_to_pos(pos, mol_type, -success_take);
		break;
	case ActionLocation::ATTACHED:
		success_take = 0;
		break;
	default:
		break;
	}

	switch (destination)
	{
	case ActionLocation::INSIDE:
		
		inside_concentrations[static_cast<int>(mol_type)] += success_take;
		break;
	case ActionLocation::OUTSIDE:
		
		env->add_molecule_to_pos(pos, mol_type, success_take);
		break;
	case ActionLocation::ATTACHED:
		for (int c = 0; c < static_cast<int>(stuck_cells.size()); c++){
			stuck_cells[c]->get_other_cell(this)->inside_concentrations[static_cast<int>(mol_type)] += success_take/static_cast<float>(stuck_cells.size());
		}
		break;
	default:
		break;
	}

	

}
void Cell::run_make_chemotaxis(Genetics::Codon* params){
	if (Genetics::all_codons_valid(params, 2)){
		organs.push_back(new ChemotaxisOrgan(this, static_cast<MoleculeType>(*params%number_of_molecule_types), *(params+1)%2 == 0));
	}
}
void Cell::split_action(Genetics::Codon* params){
	split();
	return;
}


void Cell::run_atp_to_flagella(Genetics::Codon* params){
	if (cell_type == CellType::FLAGELLA && inside_concentrations[static_cast<int>(MoleculeType::ATP)] > 0.0){
		inside_concentrations[static_cast<int>(MoleculeType::ATP)] -= .0001;
		this->add_force(Position2D{static_cast<GLfloat>(std::cos(angle_rads)*.01), static_cast<GLfloat>(std::sin(angle_rads)*.01)});
	}
	
}
void Cell::run_make_plantaese(Genetics::Codon* params){
	if (!Genetics::all_codons_valid(params, 1)) return;
	const float strength = .001;
	if (inside_concentrations[static_cast<int>(MoleculeType::ATP)] < strength) return;
	ActionLocation destination = static_cast<ActionLocation>((*params)%num_of_action_locations);
	
	switch (destination){
		case (ActionLocation::INSIDE):
			inside_concentrations[static_cast<int>(MoleculeType::ATP)] -= strength;
			inside_concentrations[static_cast<int>(MoleculeType::PLANTAESE)] += strength*10;
			break;
		case (ActionLocation::OUTSIDE):
			
			inside_concentrations[static_cast<int>(MoleculeType::ATP)] -= strength;
			env->add_molecule_to_pos(pos, MoleculeType::PLANTAESE, strength*10);
			break;
		case (ActionLocation::ATTACHED):
			inside_concentrations[static_cast<int>(MoleculeType::ATP)] -= strength;
			inside_concentrations[static_cast<int>(MoleculeType::PLANTAESE)] += strength*10;
			break;
		case (ActionLocation::NONE):
			
			break;
		default:
			std::cout<<"ActionLocation of value '"<<static_cast<int>(destination)<<"' is not an option\n";
	}
}
void Cell::run_sugar_to_atp(Genetics::Codon* params){
	if (!Genetics::all_codons_valid(params, 1)) return;
	const float strength = .1;
	if (inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] < strength*.1*10) return;
	if (inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] < strength) return;
	ActionLocation destination = static_cast<ActionLocation>((*params)%num_of_action_locations);
	
	switch (destination){
		case (ActionLocation::INSIDE):
			inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] -= strength;
	
			inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] -= strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::CO2)] += strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::ATP)] += strength*.9;
			break;
		case (ActionLocation::OUTSIDE):
			inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] -= strength;
	
			inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] -= strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::CO2)] += strength*.1;
			env->add_molecule_to_pos(pos, MoleculeType::ATP, strength*.9);
			break;
		case (ActionLocation::ATTACHED):
			inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] -= strength;
	
			inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] -= strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::CO2)] += strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::ATP)] += strength*.9;
			break;
		case (ActionLocation::NONE):
			
			break;
		default:
			std::cout<<"ActionLocation of value '"<<static_cast<int>(destination)<<"' is not an option\n";
	}

}
void Cell::run_adhere(Genetics::Codon* params){
	wants_adhere = true;
}

void Cell::run_make_chloroplast(Genetics::Codon* params){
	float cost = .1;
	if (inside_concentrations[static_cast<int>(MoleculeType::NITROGEN)] >= cost){
		inside_concentrations[static_cast<int>(MoleculeType::NITROGEN)] -= cost;

		this->num_chlorophyll++;
	}
	
}
void Cell::run_make_mitochondria(Genetics::Codon* params){
	float cost = .1;
	if (inside_concentrations[static_cast<int>(MoleculeType::NITROGEN)] >= cost && inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] >= cost){
		inside_concentrations[static_cast<int>(MoleculeType::NITROGEN)] -= cost;
		inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] -= cost;
		
		this->num_mitochondria++;
	}
}
void Cell::run_ammonification(Genetics::Codon* params){
	
	if (!Genetics::all_codons_valid(params, 1)) return;
	const float strength = .1;
	if (inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] < strength) return;
	if (inside_concentrations[static_cast<int>(MoleculeType::RUBISCO)] < strength) return;
	ActionLocation destination = static_cast<ActionLocation>((*params)%num_of_action_locations);
	
	switch (destination){
		case (ActionLocation::INSIDE):
			inside_concentrations[static_cast<int>(MoleculeType::RUBISCO)] -= strength;
	
			inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] -= strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::CO2)] += strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::NITROGEN)] += strength;
			inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] += strength;
			break;
		case (ActionLocation::OUTSIDE):
			inside_concentrations[static_cast<int>(MoleculeType::RUBISCO)] -= strength;
	
			inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] -= strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::CO2)] += strength*.1;
			
			env->add_molecule_to_pos(pos, MoleculeType::NITROGEN, strength);
			inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] += strength;
			break;
		case (ActionLocation::ATTACHED):
			inside_concentrations[static_cast<int>(MoleculeType::RUBISCO)] -= strength;
	
			inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)] -= strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::CO2)] += strength*.1;
			inside_concentrations[static_cast<int>(MoleculeType::NITROGEN)] += strength;
			inside_concentrations[static_cast<int>(MoleculeType::SUGAR)] += strength;
			break;
		case (ActionLocation::NONE):
			
			break;
		default:
			std::cout<<"ActionLocation of value '"<<static_cast<int>(destination)<<"' is not an option\n";
	}
	
}

void Cell::do_all_dna_actions(){
	
	all_dna.simulate_step(inside_concentrations, env->sample_pos(pos + Position2D{size, size}));
	
	
	for (int i = 0; i < all_dna.get_number_of_recommended_actions(); i++){

		Genetics::Codon* start_action_location = all_dna.get_recommended_action_string(i);
		
		int real_action_type = static_cast<int>((*start_action_location)%num_of_actions);
		
		(this->*all_action_functions[real_action_type])(start_action_location+1); //run function
		
	}
}

bool Cell::try_to_split(){
	
	if (inside_concentrations[static_cast<int>(MoleculeType::ATP)] > 10.0){
		
		//split();
		return true;
	}
	return false;
}

void Cell::run_cell_type(){
	
	
}
void Cell::kill_cell(){
	if (is_dead) return;
	is_dead = true;
	
	env->add_molecules_to_pos(pos, inside_concentrations);
	env->add_molecule_to_pos(pos, MoleculeType::RUBISCO, num_chlorophyll*.1);
	
	cell_manager->delete_cell(this);
}

void Cell::add_force(Position2D force){
	
	vel += Position2D{force.x / mass, force.y/mass};
	
}
void Cell::add_torque(float torque){
	angle_vel += torque / (.5 * mass * size*size);
}


void Cell::simulation_step(int current_cell_idx){
	for (int i = 0; i < number_of_molecule_types; i++){
		current_gradient_decents[i] = Position2D{-1000, -1000};
	}
	
	cell_type = CellType::PLANT;
	
	//std::cout<<"start";
	if (inside_concentrations[static_cast<int>(MoleculeType::ATP)] < 4.5 || (percent_covered > 1.0 && cell_type != CellType::NONE && false)){
		kill_cell();
		return;
	}
	
	try_to_split();
	
	
	for (int i = 0; i < static_cast<int>(stuck_cells.size()); i++){
		if (!stuck_cells[i]->get_is_disconnected()){
			
			stuck_cells[i]->apply_force_to_cell(this);
		}else{
			
			stuck_cells.erase(stuck_cells.begin() + i);
			notify_remove_connection(i);
			i--;
		}
		
	}
	
	Position2D dif_from_center = pos - Position2D{static_cast<GLfloat>(env->get_max_pos()/2.0), static_cast<GLfloat>(env->get_max_pos()/2.0)};
	float dist = std::sqrt((dif_from_center.x*dif_from_center.x) + (dif_from_center.y*dif_from_center.y));
	
	vel.x += .00005*dif_from_center.y/dist;
	vel.y += .00005*-dif_from_center.x/dist;
	
	
	pos += vel;
	
	angle_rads += angle_vel;
	
	
	
	mass = 0;

	for (int i = 0; i< number_of_molecule_types; i++){
		mass += inside_concentrations[i]/4.0;
	}
	//inside_concentrations[static_cast<int>(MoleculeType::ATP)];
	
	size = sqrt(mass/M_PI) * 10;
	
	
	
	
	
	//get touching cells in order for adhesion, doesn't need to be fast because you will really ever be touchign like 4 cells max
	std::vector<std::weak_ptr<Cell>> touching_cells = cell_manager->find_touching_cells(current_cell_idx);
	//std::cout<<"start touching cells";
	for (int i = 0; i < static_cast<int>(touching_cells.size()); i++){
		
		if (auto target_cell = touching_cells[i].lock()){
			if (!is_stuck_to_cell(target_cell.get()) && willing_for_connection(target_cell.get()) && target_cell->willing_for_connection(this)){ // if both me and the other are ready for connection, then do it

				std::shared_ptr<AdhesionConnection> new_conn(new AdhesionConnection(this, target_cell.get()));

				this->force_add_adhesion_connection(new_conn); // give ownership to the two cells
				target_cell->force_add_adhesion_connection(new_conn);

				cell_manager->add_adhesion_connection(new_conn);

			}
		}
		
	}
	
	//std::cout<<" end1\n";
	
	
	
	//cell_effiency -= abs(inside_concentrations[static_cast<int>(MoleculeType::OXYGEN)])/200000.0;
	//std::cout<<"cell_effiency: "<<cell_effiency<<"\n";
	
	if (cell_effiency < 0.0) cell_effiency = 0.0;
	
	run_chlorophyll();
	for (int i = 0; i < static_cast<int>(organs.size()); i++){
		organs[i]->run_organ();
		
	}
	/*run_cell_type();*/
	do_all_dna_actions();
	if (mass > 0){
		inside_concentrations[static_cast<int>(MoleculeType::ATP)] -= plant_cell_efficiency*mass*mass*.03;
	}
	
	percent_covered = 0.0;
	
	//std::cout<<"end2\n";
	
	
}

bool Cell::is_stuck_to_cell(Cell* client_cell){
	
	for (int i = 0; i < static_cast<int>(stuck_cells.size()); i++){
		
		if (stuck_cells[i]->c1 == client_cell || stuck_cells[i]->c2 == client_cell) return true;
		
	}
	return false;
}

void Cell::force_add_adhesion_connection(std::shared_ptr<AdhesionConnection> new_conn){
	
	stuck_cells.push_back(std::move(new_conn));
	notify_add_connection();
}

bool Cell::willing_for_connection(Cell* target_cell){
	if (stuck_cells.size() >= 3 || !wants_adhere) return false;
	wants_adhere = false;
	//std::cout<<Genetics::genetic_difference(&(this->running_dna), &(this->start_dna), &(target_cell->running_dna), &(target_cell->start_dna))<<"\n";
	if (Genetics::genetic_difference(&(this->all_dna), &(target_cell->all_dna)) > .4) return false;
	//std::cout<<Genetics::genetic_difference(&(this->running_dna), &(this->start_dna), &(target_cell->running_dna), &(target_cell->start_dna))<<" * 100 difference\n";
	
	switch (cell_type){
		case CellType::NONE:
			return false;
			break;
		case CellType::EATER:
			return true;
			break;
		case CellType::PLANT:
			return true;
			break;
		case CellType::FLAGELLA:
			return true;
			break;
		
	}
	
	
	return false;
	
}

bool Cell::get_is_dead(){
	return is_dead;
}

void Cell::add_cell_overlap(float amount){
	percent_covered += std::abs(amount/(size));
}
Position2D Cell::get_gradient_decent(MoleculeType mol_target){
	if (current_gradient_decents[static_cast<int>(mol_target)] == Position2D{-1000, -1000}){
		current_gradient_decents[static_cast<int>(mol_target)] = env->get_gradient_decent(pos, mol_target);
	}
	return current_gradient_decents[static_cast<int>(mol_target)];
}

void Cell::admin_kill_cell(){
	kill_cell();
}
	
Cell::Cell(Environment* env, CellRenderManager*) : all_dna(){
	
	cell_type = CellType::NONE;
	
	this->env = env;
	
}
Cell::Cell(Environment* env, CellRenderManager* cell_man, Position2D pos, MoleculeConcentrations conc) : all_dna(){
	
	cell_type = CellType::NONE;
	
	this->env = env;
	this->cell_manager = cell_man;
	this->pos = pos;
	this->inside_concentrations = conc;
	
	
	mass = inside_concentrations[static_cast<int>(MoleculeType::ATP)];
	size = sqrt(mass/M_PI)*10;
	
	cell_manager->check_for_new_species(this);
	
	
	
}

Cell::Cell(Environment* env, CellRenderManager* cell_man, Position2D pos, Position2D vel, MoleculeConcentrations conc, const Genetics::StringDNA& parent_dna, int specie_parent_index) : all_dna(parent_dna){
	all_dna.mutate_dna();
	
	
	
	cell_type = CellType::NONE;
	
	this->env = env;
	this->cell_manager = cell_man;
	this->pos = pos;
	this->inside_concentrations = conc;
	this->specie_parent_index = specie_parent_index;
	this->vel = vel;
	
	
	mass = inside_concentrations[static_cast<int>(MoleculeType::ATP)];
	size = sqrt(mass/M_PI)*10;
	
	
	
	cell_manager->check_for_new_species(this);
}


Cell::~Cell(){
	for (int i = 0; i < static_cast<int>(stuck_cells.size()); i++){
		
		stuck_cells[i]->disconnect_connection();
		
	}
	for (int i = 0; i < static_cast<int>(organs.size()); i++){
		delete organs[i];
	}
}



CellOrgan::CellOrgan(Cell* parent){
	this->parent = parent;
}
CellOrgan::~CellOrgan(){

}

void ChlorophyllOrgan::run_organ(){
	
}
ChlorophyllOrgan::ChlorophyllOrgan(Cell* parent) : CellOrgan(parent){
	organ_type = OrganType::CHLOROPLASTS;
	built = true;
}

void ChemotaxisOrgan::run_organ(){
	Position2D away_direction = parent->get_gradient_decent(mol_target);
	float strength = .0001;
	parent->inside_concentrations[static_cast<int>(MoleculeType::ATP)] -= strength;
	if (is_attraction){
		parent->add_force(away_direction*Position2D{-strength, -strength});
	}else{
		parent->add_force(away_direction*Position2D{strength, strength});
	}
}
ChemotaxisOrgan::ChemotaxisOrgan(Cell* parent, MoleculeType mol_target, bool is_attraction) : CellOrgan(parent){
	this->mol_target = mol_target;
	this->is_attraction = is_attraction;
	this->organ_type = OrganType::CHEMOTAXIS;
	this->built = true;
	

	
}

ChemotaxisOrgan::~ChemotaxisOrgan(){}












