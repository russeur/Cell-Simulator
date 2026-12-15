#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <implot.h>

#include <vector>
#include <numeric> 
#include <algorithm>
#include <iostream>
#include "CellManager.hpp"
#include <filesystem>




namespace MyGui
{
    void start_frame();

    inline int current_row_select = -1;
    void create_specie_menu(CellRenderManager* cell_manager);

    inline std::weak_ptr<Cell> focused_cell;
    void create_cell_menu(Environment* env);

    inline int current_pointer_action = 0;
    inline MoleculeConcentrations inject_concentrations;
    inline int current_load_dna_idx = 0;
    inline std::vector<std::string> load_dna_names;
    inline std::vector<const char*> load_dna_names_cstr;
    inline char file_name_buff[100]{};
    void create_interaction_menu();
    

    
    inline Specie_Node* focused_node;
    inline int diplay_version = 1; //0 all, 1 alive, 2 is alive + populus
    void create_specie_representation(CellRenderManager* cell_manager);
    int get_num_children(CellRenderManager* cell_manager, Specie_Node* node);
    bool draw_node(CellRenderManager* cell_manager, ImDrawList* drawList, Specie_Node* node, Position2D* start, Position2D* end, Position2D parent_pos, bool has_parent);

} // namespace MyGui





