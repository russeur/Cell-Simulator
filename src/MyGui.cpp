#include "MyGui.hpp"

void MyGui::start_frame(){
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
	
}


void MyGui::create_specie_menu(CellRenderManager* cell_manager){
	ImGui::Begin("Specie Info");
    if (ImGui::BeginTable("Specie Populations", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiCond_FirstUseEver)) {
		
		ImGui::TableSetupColumn("Specie Idx");
		ImGui::TableSetupColumn("Population");
		ImGui::TableHeadersRow();
		
		
		std::vector<size_t> idx(cell_manager->all_specie_info.size());
		std::iota(idx.begin(), idx.end(), 0);
		
		std::sort(idx.begin(), idx.end(), [&cell_manager](size_t i1, size_t i2){return cell_manager->all_specie_info[i1].population > cell_manager->all_specie_info[i2].population;});
		
		for (int i = 0; i < static_cast<int>(idx.size()); i++){
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::PushID(i);
			bool is_selected = (current_row_select == static_cast<int>(idx[i]));
			std::string label = std::to_string(static_cast<int>(idx[i]));
			if (ImGui::Selectable(label.c_str(), is_selected, ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowOverlap)) {
				current_row_select = idx[i];
				std::cout<<current_row_select<<"\n";
			}
			
			
			ImGui::TableSetColumnIndex(1);
			ImGui::Text("%i", cell_manager->all_specie_info[idx[i]].population);
			ImGui::PopID();
		}
	
		ImGui::EndTable();
	}
	ImGui::End();
}


void MyGui::create_cell_menu(Environment* env){
	
    ImGui::Begin("Cell Info", NULL, 0);
    //std::cout<<MyGui::focused_cell.lock().get()<<": x\n";
    if (auto target_cell = focused_cell.lock()){
        
		

		std::string cell_type_string = "Cell Type: ";
		
		cell_type_string += std::to_string(static_cast<int>(target_cell->cell_type));
		
		ImGui::Text("%s", cell_type_string.c_str());


		
		
		double positions[number_of_molecule_types];
		for (int i = 0; i < number_of_molecule_types; i++){
			positions[i] = i;
		}

		

		static bool isEnvironmentOpen = true;
		if (ImGui::CollapsingHeader("Environment", &isEnvironmentOpen)) 
		{
			if (ImPlot::BeginPlot("Inside Concentrations")) {
			   // 1. Setup the X axis to accept custom text labels
			   ImPlot::SetupAxis(ImAxis_X1, "Molecule Types");
			   // 2. Map the text labels to their respective numeric X coordinates
		   		// Parameters: (Axis, Positions array, Labels array, Number of items, keep_default_ticks)
			   ImPlot::SetupAxisTicks(ImAxis_X1, positions, number_of_molecule_types, mol_name);

			   ImPlot::SetupAxis(ImAxis_Y1, "Concentration Targets");

			   // 3. Draw the bars centered on those same position coordinates
			   // Parameters: (Label, X positions, Y values, Count, Width of bars)
			   ImPlot::PlotBars("Targets", target_cell->inside_concentrations.data(), number_of_molecule_types); 

			   ImPlot::EndPlot();
			}

		}






		

		static bool isRunningOpen = true;
		if (ImGui::CollapsingHeader("Running DNA", &isRunningOpen)) 
		{
			std::string dna_string = "";
			for (int i = 0; i < target_cell->all_dna.get_dna_length(); i++){
				dna_string += std::to_string(static_cast<int>(target_cell->all_dna.get_codon_val(i))) + ", ";
			}
			
			ImGui::InputText("FileName: ", &file_name_buff[0], sizeof(file_name_buff));
			//std::cout<<&file_name_buff[0]<<"\n";
			if (ImGui::Button("Save DNA")){
				Genetics::save_dna(target_cell->all_dna.dna_strand.data(), target_cell->all_dna.dna_strand.size(), std::string(&file_name_buff[0]));
			}
			ImGui::TextWrapped(dna_string.c_str());
			ImGui::Text("Chlor: %i", static_cast<int>(target_cell->num_chlorophyll));
			ImGui::Text("Mit: %i", static_cast<int>(target_cell->num_mitochondria));
			MoleculeConcentrations outside_conc = env->sample_pos(target_cell->pos + Position2D{target_cell->size, target_cell->size});
			MoleculeConcentrations inside_conc = target_cell->inside_concentrations;
			MoleculeConcentrations diff_conc;
			for (int m = 0; m < number_of_molecule_types; m++){
				diff_conc[m] = outside_conc[m] - inside_conc[m];
			}
			// Render the child window only when expanded (or always, depending on your layout/
			for (int a = 0; a < target_cell->all_dna.get_num_start_codons(); a++){
				ImGui::PushID(a);

				
				
				Genetics::Codon* start_codon = target_cell->all_dna.get_start_codon(a);
				ActionInfo* action_info = &target_cell->all_dna.all_action_info[a];
				
				std::string action_name_with_params = std::string(action_name[static_cast<int>(action_info->action_type)]);
				action_name_with_params+= std::string(" (");
				for (int pi = 0; pi < static_cast<int>(action_info->params.size()); pi++){
					action_name_with_params += std::to_string(static_cast<int>(action_info->params[pi]));
					if (pi != static_cast<int>(action_info->params.size()-1)){
						action_name_with_params+=", ";
					}
				}
				action_name_with_params += std::string(")");

				if (ImPlot::BeginPlot(action_name_with_params.c_str())) {
				   	// 1. Setup the X axis to accept custom text labels
				   	ImPlot::SetupAxis(ImAxis_X1, "Molecule Types");
				
				   	ImPlot::SetupAxisLimits(ImAxis_Y1, 0, 15);
				
				   	ImPlot::SetupAxis(ImAxis_Y1, "Concentration Ranges");
				
				   	// 3. Draw the bars centered on those same position coordinates
				   	// Parameters: (Label, X positions, Y values, Count, Width of bars)
				   	auto* drawList = ImPlot::GetPlotDrawList();
					for (int comp_i = 0; comp_i < static_cast<int>(target_cell->all_dna.all_comparison_info[a].size()); comp_i++){

					
				   		ImVec2 p1 = ImPlot::PlotToPixels(comp_i+.1f, (target_cell->all_dna.all_comparison_info[a][comp_i].mid_val)+(target_cell->all_dna.all_comparison_info[a][comp_i].range));
						ImVec2 p2 = ImPlot::PlotToPixels(comp_i+1, (target_cell->all_dna.all_comparison_info[a][comp_i].mid_val)-(target_cell->all_dna.all_comparison_info[a][comp_i].range));
						drawList->AddRectFilled(
    	       			   p1,
    	       			   p2,
    	       			   IM_COL32(70, 130, 255, 255),
    	       			   5.0f
						);

						ImVec2 lp1 = ImPlot::PlotToPixels(comp_i+.1f, target_cell->all_dna.get_action_target_actual(target_cell->all_dna.all_comparison_info[a][comp_i].comp_type, target_cell->all_dna.all_comparison_info[a][comp_i].target_mol, diff_conc, inside_conc, outside_conc));
						ImVec2 lp2 = ImPlot::PlotToPixels(comp_i+1, target_cell->all_dna.get_action_target_actual(target_cell->all_dna.all_comparison_info[a][comp_i].comp_type, target_cell->all_dna.all_comparison_info[a][comp_i].target_mol, diff_conc, inside_conc, outside_conc));


						drawList->AddLine(lp1, lp2, IM_COL32(255, 255, 0, 255), 2.0f);
						drawList->AddText(
            			    ImVec2(p1.x + 6, p1.y + 5),
            			    IM_COL32(255, 255, 255, 255),
            			    mol_name[static_cast<int>(target_cell->all_dna.all_comparison_info[a][comp_i].target_mol)]
            			);
					}
					
				   	ImPlot::EndPlot();
				}
				ImGui::PopID();
			}
			

			
			
			
		}
		

	}else{
		focused_cell.reset();
	}
    ImGui::End();
	

}


void MyGui::create_interaction_menu(){

    ImGui::Begin("Interactions", NULL, 0);

    ImGui::RadioButton("Regular", &current_pointer_action, 0);ImGui::SameLine();
    ImGui::RadioButton("Kill", &current_pointer_action, 1);ImGui::SameLine();
    ImGui::RadioButton("Build", &current_pointer_action, 2);ImGui::SameLine();
    ImGui::RadioButton("Inject", &current_pointer_action, 3);ImGui::SameLine();
    ImGui::RadioButton("Spawn", &current_pointer_action, 4);


    switch (current_pointer_action)
    {
    case 0:
        
        break;
    case 1:
        
        break;
    case 2:
        
        break;
    case 3:
        for (int mol = 0; mol<number_of_molecule_types; mol++){
            ImGui::SliderFloat(mol_name[mol], &inject_concentrations[mol], -1.0f, 1.0f, "%.2f");
        }
        
        
        break;
    case 4:
		if (ImGui::Button("Update File List")){
			load_dna_names.clear();
			load_dna_names_cstr.clear();
			for (const auto & entry : std::filesystem::directory_iterator("../save/dna")){
				
				
        		load_dna_names.push_back(entry.path().stem().string());
				load_dna_names_cstr.push_back(load_dna_names[load_dna_names.size()-1].c_str());
				current_load_dna_idx = 0;
			}
		}
		
		//std::cout<<"\n";
        ImGui::Combo("Load Saved DNA: ", &current_load_dna_idx, load_dna_names_cstr.data(), load_dna_names_cstr.size());
        break;
    default:
        break;
    }



    ImGui::End();

}


void MyGui::create_specie_representation(CellRenderManager* cell_manager){
	ImGui::Begin("Specie Chart");

	auto* drawList = ImPlot::GetPlotDrawList();

	

	if (ImPlot::BeginPlot("Cell Type")) {
		
		Position2D start = Position2D{0, 0};
		Position2D end = Position2D{0, 0};
		int i = 0;
		for (auto& head: cell_manager->head_specie_nodes){
			ImGui::PushID(i);
			draw_node(cell_manager, drawList, &(head) , &end, &end, Position2D{0, 0}, false);
			ImGui::PopID();
			i++;
		}
		ImPlot::EndPlot();
	}

	ImGui::End();
}

int MyGui::get_num_children(CellRenderManager* cell_manager, Specie_Node* node){ 
	

	
	int i = 0;
	for (auto& child: node->children){
		if (diplay_version == 1 && cell_manager->all_specie_info[child.specie_idx].population > 0){
			
			i++;
		}
		i += get_num_children(cell_manager, &child);
	}

	return i;
}


bool MyGui::draw_node(CellRenderManager* cell_manager, ImDrawList* drawList, Specie_Node* node, Position2D* start, Position2D* end, Position2D parent_pos, bool has_parent){
	
	if (node->children.size() == 0 && diplay_version == 1 && cell_manager->all_specie_info[node->specie_idx].population <= 0){
		return false;
	}

	Position2D child_start = *end;
	Position2D child_end = *end;

	end->x += std::max(get_num_children(cell_manager, node) * 10, 10);
	Position2D this_position = Position2D{child_start.x + (end->x - child_start.x)*.5, cell_manager->all_specie_info[node->specie_idx].time};

	
	bool rendered_a_child = false;
	int i = 0;
	for (auto& child: node->children){
		ImGui::PushID(i);
		rendered_a_child = draw_node(cell_manager, drawList, &child, &child_start, &child_end, this_position, true) || rendered_a_child;
		i++;
		ImGui::PopID();
	}
	if (!rendered_a_child && diplay_version == 1 && cell_manager->all_specie_info[node->specie_idx].population <= 0){
		return false;
	}

	ImU32 color = IM_COL32(70, 130, 255, 255);
	if (current_row_select == node->specie_idx){
		color = IM_COL32(255, 130, 255, 255);
		focused_node = node;
	}

	drawList->AddCircleFilled(
       ImPlot::PlotToPixels(this_position.x, this_position.y),
	   5,
       color,
       0
	);
	ImVec2 pixel_pos = ImPlot::PlotToPixels(this_position.x, this_position.y);
	pixel_pos = {pixel_pos.x - 5.0, pixel_pos.y - 5.0};
    ImGui::SetCursorScreenPos(pixel_pos);
    if (ImGui::InvisibleButton("Point Action", ImVec2{10.0, 10.0})) {
        focused_node = node;
		current_row_select = node->specie_idx;
    }

	if (has_parent){
		drawList->AddLine(
			ImPlot::PlotToPixels(this_position.x, this_position.y),
			ImPlot::PlotToPixels(parent_pos.x, parent_pos.y),
			IM_COL32(255, 255, 255, 255),
			1.0
		);
	}

	return true;
	
}


