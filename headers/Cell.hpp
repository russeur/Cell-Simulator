
#pragma once

#include "Molecules.hpp"
#include "Environment.hpp"
#include "DNA.hpp"

#include <memory>
#include <cmath>


class CellRenderManager;
class AdhesionConnection;
class Cell;



constexpr int num_of_organ_types = 4;
enum class OrganType{
	MITOCONDRIA, //convert oxygen to acid
	CHLOROPLASTS, // convert food to oxygen
	FLAGELLA,
	CHEMOTAXIS
	
};



class CellOrgan;




constexpr float plant_cell_efficiency = .0001;

class Cell{
	typedef void (Cell::*Action_Function)(Genetics::Codon*);

	void run_chlorophyll();
	void run_eater_type();
	void run_flagella_type();
	void split();
	
	void run_transport_molecule(Genetics::Codon* params);
	void run_make_chemotaxis(Genetics::Codon* params);
	void split_action(Genetics::Codon* params);
	void run_atp_to_flagella(Genetics::Codon* params);
	void run_make_plantaese(Genetics::Codon* params);
	void run_sugar_to_atp(Genetics::Codon* params);
	void run_adhere(Genetics::Codon* params);
	void run_make_chloroplast(Genetics::Codon* params);
	void run_make_mitochondria(Genetics::Codon* params);
	void run_ammonification(Genetics::Codon* params);

	void do_all_dna_actions();

	static constexpr Action_Function all_action_functions[num_of_actions] = {
		&Cell::run_transport_molecule,
		&Cell::run_make_chemotaxis,
		&Cell::split_action,
		&Cell::run_atp_to_flagella,
		&Cell::run_make_plantaese,
		&Cell::run_sugar_to_atp,
		&Cell::run_adhere,
		&Cell::run_make_chloroplast,
		&Cell::run_make_mitochondria,
		&Cell::run_ammonification
	};
	
	virtual void notify_add_connection() = 0;
	virtual void notify_remove_connection(int i) = 0;
	
	bool is_dead = false; //if true then this cell shouldn't be able to do anything and is really just waiting to be safely freed by manager
	bool wants_adhere = false;

	Position2D current_gradient_decents[number_of_molecule_types]; // usually filled with -1000, if not then it is the current decent, used by get_gradient_decent(mol_target)
	
	protected:
	
	
	
	
	bool try_to_split();
	void run_cell_type();

	void kill_cell();
	
	
	
	
	public:
	int num_chlorophyll = 0;
	int num_mitochondria = 0;
	
	
	

	std::vector<CellOrgan*> organs;//Is a pointer becuase they are virtual classes
	float cell_effiency = 1.0; // very general metric that will mostly only be lowered by bad things, like overexposure to OXYGEN
	float percent_covered = 0.0;
	
	int specie_parent_index = -1;
	
	Genetics::StringDNA all_dna;
	
	
	Environment* env;
	CellRenderManager* cell_manager;
	CellType cell_type = CellType::EATER; // chosen from starting_genes
	float size = 0; // based solely on food inside of cell
	float mass = 0; // mass and volume in this case are equivelent
	
	Position2D pos = Position2D{0, 0}; // based on center of cell/circle
	float angle_rads = 0; // in radians
	
	Position2D vel = Position2D{0.0, 0.0};
	float angle_vel = 0; // in rans
	
	
	
	
	
	
	
	
	
	std::vector<std::shared_ptr<AdhesionConnection>> stuck_cells; // list of all cells stuck to this one
	
	
	MoleculeConcentrations inside_concentrations;
	
	
	
	void add_force(Position2D force);
	void add_torque(float torque);
	
	void simulation_step(int current_cell_idx);
	bool is_stuck_to_cell(Cell*);
	void force_add_adhesion_connection(std::shared_ptr<AdhesionConnection>);
	
	
	bool willing_for_connection(Cell* target_cell); // true if it can connect, false if not
	bool get_is_dead();
	
	
	void add_cell_overlap(float amount); // amount = distance from one cicle's circumferance agaisnt this ones
	Position2D get_gradient_decent(MoleculeType);
	
	
	void admin_kill_cell();

	Cell(Environment*, CellRenderManager*);
	Cell(Environment*, CellRenderManager*, Position2D, MoleculeConcentrations);
	Cell(Environment*, CellRenderManager*, Position2D, Position2D vel, MoleculeConcentrations, const Genetics::StringDNA& parent_dna, int specie_parent_index);
	virtual ~Cell();
	
	
	
	
	
};

class CellOrgan{
	public:
	OrganType organ_type;
	bool built = false;
	Cell* parent;

	virtual void run_organ() = 0;
	CellOrgan(Cell* parent);
	virtual ~CellOrgan();
};
class MitochondriaOrgan : public CellOrgan{
	public:
	virtual void run_organ();

};
class ChlorophyllOrgan : public CellOrgan{
	public:
	
	virtual void run_organ();

	ChlorophyllOrgan(Cell* parent);
};
class FlagellaOrgan : public CellOrgan{
	public:
	virtual void run_organ();

};
class ChemotaxisOrgan : public CellOrgan{
	public:
	virtual void run_organ();
	MoleculeType mol_target;
	bool is_attraction;

	ChemotaxisOrgan(Cell* parent, MoleculeType mol_target, bool is_attraction);
	virtual ~ChemotaxisOrgan();
};
