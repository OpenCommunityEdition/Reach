#pragma once
#ifndef __CUI_SCREEN_LOADER_H__
#define __CUI_SCREEN_LOADER_H__

#include "omaha\interface\cui\cui_load.h"
#include "omaha\interface\cui\cui_definitions.h"
#include "omaha\interface\cui\cui_binding_sequence.h"
#include "omaha\interface\cui\cui_vector.h"

class c_cui_screen_loader
{
public:
    c_cui_screen_loader(c_cui_load_error_collection * load_errors, long resolution, long theme);
    c_cui_screen_widget * load(long screen_tag_index);

private:
    void load(long tag_index, s_cui_component_screen_definition const * screen_definition);
    void load_templates(s_cui_component_screen_definition const * screen_definition);
    void create_components(s_cui_component_screen_definition const * screen_definition);
    void parent_components(s_cui_component_screen_definition const * screen_definition, c_cui_component ** first);
    void load_component_long_and_bool_properties(s_tag_block const * block, c_cui_component * component, long first_property, long last_property);
    void load_component_real_properties(s_tag_block const * block, c_cui_component * component, long first_property, long last_property);
    void load_component_tag_reference_properties(s_tag_block const * block, c_cui_component * component, long first_property, long last_property);
    void load_component_argb_color_properties(s_tag_block const * block, c_cui_component * component, long first_property, long last_property);
    void load_component_string_id_and_component_ptr_properties(s_cui_component_screen_definition const * screen_definition, s_tag_block const * block, c_cui_component * component, c_cui_component ** first, long first_property, long last_property);
    void load_component_overlay_properties(s_cui_component_screen_definition const * screen_definition, s_cui_properties_definition const * properties, c_cui_component * component, c_cui_component ** first);
    void load_component_overlay_properties(s_cui_component_screen_definition const * screen_definition, long resolution, long theme, long name, c_cui_component * component, c_cui_component ** first);
    void load_component_properties(s_cui_component_screen_definition const * screen_definition, long name, c_cui_component * component, c_cui_component ** first);
    void build_bindings(s_cui_component_screen_definition const * screen_definition, c_cui_component ** first, s_cui_property_binding * first_binding);
    void build_binding_scopes(c_cui_component * component, c_cui_component * replicator, c_cui_component * root);
    void build_binding_scope_contexts();
    void initialize_binding_scope_contexts(c_cui_component * component, c_cui_binding_context * parent);

    c_cui_load_error_collection * m_load_errors;
    long m_resolution;
    long m_theme;
    c_cui_static_vector<c_cui_component *, 8192> m_components;
    c_cui_static_vector<s_cui_property_binding, 8192> m_bindings;
    c_cui_screen_widget * m_screen;
};

#endif // __CUI_SCREEN_LOADER_H__
