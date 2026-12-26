#include <omaha/render_methods/render_method_types.h>
#include <string.h>

#define DEFINE_SHADER_TAG(name, postprocess, missing, save) \
    static s_tag_struct_legacy_vtable const name##_struct_definition_vtable = \
        { 0, postprocess, c_render_method_##name::new_block_proc }; \
    static s_tag_struct_manual_fixup_definition const name##_struct_definition_manual_fixup = {}; \
    static c_legacy_tag_struct_vtable_shim name##_struct_definition_vtable_shim( \
        &name##_struct_definition_vtable, &name##_struct_definition_manual_fixup); \
    s_tag_group_legacy_vtable legacy_##name##_vtable = { 0, missing, save }; \
    s_tag_group_stream_definition legacy_##name##_stream_definition = {}; \
    s_tag_group_sync_definition legacy_##name##_xsync_declaration = {}; \
    c_legacy_tag_group_vtable_shim legacy_##name##_vtable_shim( \
        &legacy_##name##_vtable, &legacy_##name##_stream_definition, &legacy_##name##_xsync_declaration)

DEFINE_SHADER_TAG(shader, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_custom, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_halogram, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_fur, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_fur_stencil, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_foliage, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_glass, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_skin, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_cortana, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);

static s_tag_struct_legacy_vtable const material_type_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const material_type_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim material_type_struct_vtable_shim(
    &material_type_struct_vtable, &material_type_struct_manual_fixup);

DEFINE_SHADER_TAG(shader_terrain, c_render_method_shader_terrain::postprocess_shader,
    0, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_mux_material, c_render_method_shader_mux_material::postprocess_shader,
    c_render_method_shader::missing_shader_proc, 0);
DEFINE_SHADER_TAG(shader_mux, c_render_method_shader_mux::postprocess_shader,
    0, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_particle, 0,
    0, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_contrail, 0,
    0, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_light_volume, 0,
    0, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_beam, 0,
    0, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_decal, c_render_method_shader_decal::postprocess_shader,
    0, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_water, c_render_method_shader_water::postprocess_shader,
    0, c_render_method::on_save);
DEFINE_SHADER_TAG(shader_screen, c_render_method_shader::postprocess_shader,
    c_render_method_shader::missing_shader_proc, c_render_method::on_save);

#undef DEFINE_SHADER_TAG


bool c_render_method_shader::new_block_proc(void *block)
{
    c_render_method_shader *shader = static_cast<c_render_method_shader *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\shader");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_custom::new_block_proc(void *block)
{
    c_render_method_shader_custom *shader = static_cast<c_render_method_shader_custom *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\custom");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_halogram::new_block_proc(void *block)
{
    c_render_method_shader_halogram *shader = static_cast<c_render_method_shader_halogram *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\halogram");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_fur::new_block_proc(void *block)
{
    c_render_method_shader_fur *shader = static_cast<c_render_method_shader_fur *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\fur");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_fur_stencil::new_block_proc(void *block)
{
    c_render_method_shader_fur_stencil *shader = static_cast<c_render_method_shader_fur_stencil *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\fur_stencil");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_foliage::new_block_proc(void *block)
{
    c_render_method_shader_foliage *shader = static_cast<c_render_method_shader_foliage *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\foliage");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_glass::new_block_proc(void *block)
{
    c_render_method_shader_glass *shader = static_cast<c_render_method_shader_glass *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\glass");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_skin::new_block_proc(void *block)
{
    c_render_method_shader_skin *shader = static_cast<c_render_method_shader_skin *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\skin");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_cortana::new_block_proc(void *block)
{
    c_render_method_shader_cortana *shader = static_cast<c_render_method_shader_cortana *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\cortana");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_terrain::new_block_proc(void *block)
{
    c_render_method_shader_terrain *shader = static_cast<c_render_method_shader_terrain *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\terrain");
    shader->version = 1;
    return true;
}

bool c_render_method_shader_mux_material::new_block_proc(void *block)
{
    c_render_method_shader_mux_material *shader = static_cast<c_render_method_shader_mux_material *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\mux_material");
    shader->version = 8;
    return true;
}

bool c_render_method_shader_mux::new_block_proc(void *block)
{
    c_render_method_shader_mux *shader = static_cast<c_render_method_shader_mux *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\mux");
    shader->version = 1;
    return true;
}

bool c_render_method_shader_particle::new_block_proc(void *block)
{
    c_render_method_shader_particle *shader = static_cast<c_render_method_shader_particle *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\particle");
    shader->defaults[0] = 1.0f;
    shader->defaults[1] = 1.0f;
    shader->defaults[2] = 1.0f;
    shader->defaults[3] = 1.0f;
    shader->defaults[4] = 1.0f;
    shader->defaults[5] = 1.0f;
    shader->defaults[6] = 0.5f;
    shader->defaults[7] = 2.0f;
    shader->defaults[8] = 1.0f;
    return true;
}

bool c_render_method_shader_contrail::new_block_proc(void *block)
{
    c_render_method_shader_contrail *shader = static_cast<c_render_method_shader_contrail *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\contrail");
    return true;
}

bool c_render_method_shader_light_volume::new_block_proc(void *block)
{
    c_render_method_shader_light_volume *shader = static_cast<c_render_method_shader_light_volume *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\light_volume");
    return true;
}

bool c_render_method_shader_beam::new_block_proc(void *block)
{
    c_render_method_shader_beam *shader = static_cast<c_render_method_shader_beam *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\beam");
    return true;
}

bool c_render_method_shader_decal::new_block_proc(void *block)
{
    c_render_method_shader_decal *shader = static_cast<c_render_method_shader_decal *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\decal");
    return true;
}

bool c_render_method_shader_water::new_block_proc(void *block)
{
    c_render_method_shader_water *shader = static_cast<c_render_method_shader_water *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\water");
    return true;
}

bool c_render_method_shader_screen::new_block_proc(void *block)
{
    c_render_method_shader_screen *shader = static_cast<c_render_method_shader_screen *>(block);
    tag_reference_set_from_location(&shader->definition, static_cast<e_tag_group_location>(1), 'rmdf', "shaders\\screen");
    return true;
}

void update_misc_category(c_render_method *shader)
{
    long definition_index = shader->definition.index;
    bool loaded = definition_index != NONE;
    if (!loaded)
        definition_index = tag_load('rmdf', shader->definition.name, 15);
    if (definition_index != NONE)
    {
        c_render_method_definition const *definition = c_render_method_definition::get(definition_index);
        long category = definition->get_category_index_by_name("misc");
        if (category != NONE)
        {
            short option = shader->get_selected_option(category);
            if (option == 3)
                shader->set_selected_option(category, 1);
            else if (option != -1)
                shader->set_selected_option(category, 0);
        }
        if (!loaded)
            tag_unload(definition_index);
    }
}

void update_mip_bias(c_render_method *shader)
{
    for (long i = 0; i < shader->parameters.count; ++i)
    {
        s_render_method_parameter *parameter = shader->get_parameter_modifiable(i);
        if (parameter->type == 0 && (parameter->flags & 32))
            parameter->mip_bias += 8;
    }
}

c_global_material_type &c_global_material_type::operator=(c_global_material_type const &other)
{
    m_index = other.m_index;
    return *this;
}

bool c_global_material_type::operator!=(c_global_material_type const &other) const
{
    return m_index != other.m_index;
}

c_render_method_shader_terrain const *c_render_method_shader_terrain::get(long index)
{
    return static_cast<c_render_method_shader_terrain const *>(tag_get('rmtr', index));
}

void c_render_method_shader_terrain::version_update(long index, c_render_method_shader_terrain *shader)
{
    switch (shader->version)
    {
    case 0:
        update_mip_bias(shader);
        shader->version = 1;
        break;
    }
}

bool c_render_method_shader_terrain::postprocess_shader(long index, void *block, bool for_editor)
{
    c_render_method_shader_terrain *shader = static_cast<c_render_method_shader_terrain *>(block);
    version_update(index, shader);
    if (!for_editor && global_scenario_game_globals_index_get() != NONE)
    {
        bool single_material = true;
        for (long i = 0; i < 4; ++i)
        {
            if ((shader->material_names[i] == 0 || shader->material_names[i] == -1) &&
                shader->get_reference_shader('rmtr', for_editor))
            {
                c_render_method_shader_terrain const *reference = get(shader->reference_shader.index);
                if (reference)
                    shader->material_names[i] = reference->material_names[i];
            }
            c_global_material_type material = global_material_name_resolve(shader->material_names[i], _material_usage_type_collision);
            shader->materials[i] = material;
            if (i > 0 && shader->materials[i - 1] != material)
                single_material = false;
        }
        shader->single_material = single_material;
    }
    return true;
}

c_render_method_shader_mux const *c_render_method_shader_mux::get(long index)
{
    return static_cast<c_render_method_shader_mux const *>(tag_get('rmmx', index));
}

void c_render_method_shader_mux::version_update(long index, c_render_method_shader_mux *shader)
{
    switch (shader->version)
    {
    case 0:
        update_mip_bias(shader);
        shader->version = 1;
        break;
    }
}

bool c_render_method_shader_mux::postprocess_shader(long index, void *block, bool for_editor)
{
    c_render_method_shader_mux *shader = static_cast<c_render_method_shader_mux *>(block);
    version_update(index, shader);
    if (!for_editor && scenario_try_and_get_game_globals())
    {
        bool single_material = true;
        for (long i = 0; i < 8; ++i)
        {
            if ((shader->material_names[i] == 0 || shader->material_names[i] == -1) &&
                shader->get_reference_shader('rmmx', for_editor))
            {
                c_render_method_shader_mux const *reference = get(shader->reference_shader.index);
                if (reference)
                    shader->material_names[i] = reference->material_names[i];
            }
            c_global_material_type material = global_material_name_resolve(shader->material_names[i], _material_usage_type_collision);
            shader->materials[i] = material;
            if (i > 0 && shader->materials[i - 1] != material)
                single_material = false;
        }
        shader->single_material = single_material;
    }
    return true;
}

bool c_render_method_shader_mux_material::postprocess_shader(long index, void *block, bool for_editor)
{
    return for_editor;
}

short c_render_method::get_option_count() const
{
    return static_cast<short>(options.count);
}

short c_render_method::add_parameter()
{
    return static_cast<short>(tag_block_add_element(&parameters));
}

c_render_method_shader const *c_render_method_shader::get(long index)
{
    return static_cast<c_render_method_shader const *>(tag_get('rmsh', index));
}

void c_render_method_shader::missing_shader_proc(unsigned long group, char const *name,
    unsigned long flags, unsigned long shader_group, char const *shader_name, long *out_index)
{
    long index = tag_load(shader_group, "shaders\\invalid", 128);
    if (index != NONE)
    {
        long copy = tag_copy(index);
        if (copy != NONE)
        {
            tag_rename(copy, shader_name);
            *out_index = copy;
        }
    }
}

bool c_render_method_shader_water::is_ocean() const
{
    return false;
}

bool is_ocean_shader(long index)
{
    return false;
}

bool is_tessellateable_shader(long index)
{
    bool valid = false;
    unsigned long shader_group = tag_get_group_tag(index);
    if (shader_group == 'rmsh')
        valid = true;
    return valid;
}

// Parameter conversions

s_render_method_animated_parameter *c_render_method::get_animated_parameter_modifiable(s_render_method_parameter *parameter, short index)
{
    return static_cast<s_render_method_animated_parameter *>(tag_block_get_element_with_size(
        &parameter->animated_parameters, index, sizeof(s_render_method_animated_parameter)));
}

void c_render_method_shader::convert_parameter_roughness_to_power(s_render_method_parameter *parameter)
{
    if (parameter->animated_parameters.count > 0)
    {
        s_render_method_animated_parameter *animated_parameter = get_animated_parameter_modifiable(parameter, 0);
        c_function_definition_editor editor(&animated_parameter->function);
        float roughness = animated_parameter->function.evaluate_scalar(0.0f, 1.0f);
        float power = roughness_to_power(roughness);
        editor.set_function_type(c_function_definition::_function_type_constant);
        editor.set_constant(0, power);
    }
}

void c_render_method_shader::convert_parameter_power_to_roughness(s_render_method_parameter *parameter)
{
    if (parameter->animated_parameters.count > 0)
    {
        s_render_method_animated_parameter *animated_parameter = get_animated_parameter_modifiable(parameter, 0);
        c_function_definition_editor editor(&animated_parameter->function);
        float power = animated_parameter->function.evaluate_scalar(0.0f, 1.0f);
        float roughness = power_to_roughness(power);
        editor.set_function_type(c_function_definition::_function_type_constant);
        editor.set_constant(0, roughness);
    }
}

long c_render_method_shader::copy_or_create_parameter(c_render_method_shader *shader, long source_index, long name, long type, void (*convert)(s_render_method_parameter *))
{
    long index = shader->find_parameter_index(name, type);
    if (index == NONE)
        index = shader->add_parameter();

    s_render_method_parameter *parameter = shader->get_parameter_modifiable(index);
    parameter->clone(shader->get_parameter(source_index));
    parameter->name = name;
    if (convert)
        convert(parameter);
    return index;
}

void c_render_method_shader::copy_across_power_to_roughness(c_render_method_shader *shader, e_meta_parameter_direction direction)
{
    if (direction == _to_roughness)
    {
        long normal_specular_power = shader->find_parameter_index(string_id_new("normal_specular_power"), 2);
        if (normal_specular_power == NONE)
            normal_specular_power = shader->find_parameter_index(string_id_new("specular_power"), 2);
        if (normal_specular_power != NONE)
            copy_or_create_parameter(shader, normal_specular_power, string_id_new("roughness"), 2, convert_parameter_power_to_roughness);

        long glancing_specular_power = shader->find_parameter_index(string_id_new("glancing_specular_power"), 2);
        if (glancing_specular_power != NONE)
            copy_or_create_parameter(shader, glancing_specular_power, string_id_new("glancing_roughness"), 2, convert_parameter_power_to_roughness);
    }
    else
    {
        long normal_roughness_index = shader->find_parameter_index(string_id_new("roughness"), 2);
        long glancing_roughness_index = shader->find_parameter_index(string_id_new("glancing_roughness"), 2);
        long analytical_roughness_index = shader->find_parameter_index(string_id_new("analytical_roughness"), 2);
        if (shader->test_category_option("material_model", "two_lobe_phong"))
        {
            if (normal_roughness_index != NONE)
                copy_or_create_parameter(shader, normal_roughness_index, string_id_new("normal_specular_power"), 2, convert_parameter_roughness_to_power);
            if (glancing_roughness_index != NONE)
                copy_or_create_parameter(shader, glancing_roughness_index, string_id_new("glancing_specular_power"), 2, convert_parameter_roughness_to_power);
            if (analytical_roughness_index != NONE)
                copy_or_create_parameter(shader, analytical_roughness_index, string_id_new("analytical_power"), 2, convert_parameter_roughness_to_power);
        }
        if (shader->test_category_option("material_model", "hair"))
        {
            if (normal_roughness_index != NONE)
                copy_or_create_parameter(shader, normal_roughness_index, string_id_new("specular_power"), 2, convert_parameter_roughness_to_power);
        }
    }
}

c_function_definition::e_function_type c_function_definition_editor::get_function_type() const
{
    return m_definition->get_function_type();
}

float c_function_definition_editor::evaluate_scalar(float input, float range) const
{
    return m_definition->evaluate_scalar(input, range);
}

unsigned long c_function_definition_editor::get_color(unsigned char index) const
{
    return m_definition->get_color(index);
}

float roughness_to_power(float roughness)
{
    roughness = roughness > 0.01f ? roughness : 0.01f;
    float power = 0.272909999f * pow(roughness, -1.39730000f);
    power = power > 0.0f ? power : 0.0f;
    return power;
}

float power_to_roughness(float power)
{
    power = (power > 0.01f ? power : 0.01f) < 2000.0f ? (power > 0.01f ? power : 0.01f) : 2000.0f;
    float roughness = 0.553772986f * pow(power, -0.455100000f);
    roughness = (roughness > 0.0f ? roughness : 0.0f) < 1.0f ? (roughness > 0.0f ? roughness : 0.0f) : 1.0f;
    return roughness;
}

float shader_parameter_get_real_value(s_render_method_parameter const *parameter)
{
    float result = 0.0f;
    if (parameter->animated_parameters.count > 0)
    {
        for (long i = 0; i < parameter->animated_parameters.count; ++i)
        {
            s_render_method_animated_parameter const *animated_parameter = static_cast<s_render_method_animated_parameter const *>(
                tag_block_get_element_with_size(&parameter->animated_parameters, i, sizeof(s_render_method_animated_parameter)));
            float value = animated_parameter->function.evaluate_legacy(0.0f, 0.0f);
            if (animated_parameter->type == 0)
            {
                result = animated_parameter->function.map_to_output_range_legacy(value);
                break;
            }
        }
    }
    return result;
}

void shader_scale_real_parameter(c_render_method_shader *shader, long shader_index, long parameter_index, float value)
{
    s_render_method_parameter *parameter = shader->get_parameter_modifiable(parameter_index);
    if (parameter->animated_parameters.count > 0)
    {
        s_render_method_animated_parameter *animated_parameter = static_cast<s_render_method_animated_parameter *>(
            tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
        animated_parameter->function.rescale(value);
    }
    else
    {
        generate_event(_event_error, "shader %s parameter %s doesn't have an animated paramter function\n",
            tag_get_name(shader_index), string_id_get_string_const(parameter->name));
    }
}

void shader_set_real_parameter(c_render_method_shader *shader, long shader_index, long parameter_index, float value)
{
    s_render_method_parameter *parameter = shader->get_parameter_modifiable(parameter_index);
    if (parameter->animated_parameters.count > 0)
    {
        s_render_method_animated_parameter *animated_parameter = static_cast<s_render_method_animated_parameter *>(
            tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
        c_function_definition_editor editor(&animated_parameter->function);
        animated_parameter->type = 0;
        editor.set_function_type(c_function_definition::_function_type_constant);
        editor.set_constant(0, value);
    }
    else
    {
        generate_event(_event_error, "shader %s parameter %s doesn't have an animated paramter function\n",
            tag_get_name(shader_index), string_id_get_string_const(parameter->name));
    }
}

template<typename t_element>
t_element *parameter_block_add_typed_element(s_tag_block &block)
{
    t_element *parameter = NULL;
    long index = tag_block_add_element(&block);
    if (index != NONE)
        parameter = static_cast<t_element *>(tag_block_get_element_with_size(&block, index, sizeof(t_element)));
    return parameter;
}

void render_method_shader_add_color_parameter(c_render_method_shader *shader, long name, rgb_color const *color)
{
    long index = shader->add_parameter();
    if (index != NONE)
    {
        s_render_method_parameter *parameter = shader->get_parameter_modifiable(index);
        if (parameter)
            render_method_shader_set_color_parameter(parameter, name, color);
    }
}

void render_method_shader_set_real_parameter(c_render_method_shader *shader, long name, float value, bool create)
{
    s_render_method_parameter *parameter = shader->find_parameter_editable(name, 2);
    if (!parameter && create)
    {
        long index = shader->add_parameter();
        if (index != NONE)
            parameter = shader->get_parameter_modifiable(index);
    }
    if (parameter)
        render_method_shader_set_real_parameter(parameter, name, value);
}

void render_method_shader_set_real_parameter(s_render_method_parameter *parameter, long name, float value)
{
    parameter->name = name;
    parameter->type = 2;
    s_render_method_animated_parameter *animated_parameter =
        parameter_block_add_typed_element<s_render_method_animated_parameter>(parameter->animated_parameters);
    animated_parameter->type = 0;
    c_function_definition_editor editor(&animated_parameter->function);
    editor.set_function_type(c_function_definition::_function_type_constant);
    editor.set_ranged(false);
    editor.set_clamp_range_min(value);
    editor.set_clamp_range_max(value);
}

void render_method_shader_set_color_parameter(s_render_method_parameter *parameter, long name, rgb_color const *color)
{
    parameter->name = name;
    parameter->type = 1;
    s_render_method_animated_parameter *animated =
        parameter_block_add_typed_element<s_render_method_animated_parameter>(parameter->animated_parameters);
    animated->type = 1;
    animated->time_period = 10.0f;
    c_function_definition_editor editor(&animated->function);
    editor.set_function_type(c_function_definition::_function_type_constant);
    editor.set_color_graph_type(c_function_definition::_color_graph_two_colors);
    editor.set_color(0, real_rgb_color_to_pixel32(color));
    editor.set_color(1, real_rgb_color_to_pixel32(color));
}

void render_method_shader_set_argb_color_parameter(s_render_method_parameter *parameter, long name, rgb_color const *color)
{
    parameter->name = name;
    parameter->type = 5;
    s_render_method_animated_parameter *animated =
        parameter_block_add_typed_element<s_render_method_animated_parameter>(parameter->animated_parameters);
    animated->type = 1;
    animated->time_period = 10.0f;
    c_function_definition_editor editor(&animated->function);
    editor.set_function_type(c_function_definition::_function_type_constant);
    editor.set_color_graph_type(c_function_definition::_color_graph_two_colors);
    editor.set_color(0, real_rgb_color_to_pixel32(color));
    editor.set_color(1, real_rgb_color_to_pixel32(color));
}

argb_color shader_parameter_get_color(s_render_method_parameter const *parameter)
{
    argb_color result;
    result.red = result.green = result.blue = result.alpha = 0.0f;
    for (long i = 0; i < parameter->animated_parameters.count; ++i)
    {
        s_render_method_animated_parameter const *animated = static_cast<s_render_method_animated_parameter const *>(
            tag_block_get_element_with_size(&parameter->animated_parameters, i, sizeof(s_render_method_animated_parameter)));
        switch (animated->type)
        {
        case 8:
            result.alpha = animated->function.evaluate_scalar(0.0f, 0.0f);
            break;
        case 1:
            animated->function.evaluate_color(0.0f, 0.0f, &result.rgb);
            break;
        }
    }
    return result;
}

void c_render_method_shader::update_approximate_specular_type(c_render_method_shader *shader)
{
    float roughness = 0.0f;
    s_render_method_parameter *parameter = NULL;
    long index = shader->find_parameter_index(string_id_new("analytical_roughness"), 2);
    if (NONE != index)
        parameter = shader->get_parameter_modifiable(index);
    if (parameter)
        roughness = shader_parameter_get_real_value(parameter);
    else
    {
        s_render_method_option_parameter const *option = shader->get_default_parameter("material_model", "analytical_roughness");
        if (option)
            roughness = option->default_real;
    }
    float power = roughness_to_power(roughness);
    float specular_type = 0.66f;
    if (power > 12.0f)
    {
        specular_type = 0.33f;
        if (power > 30.0f)
            specular_type = 0.0f;
    }
    render_method_shader_set_real_parameter(shader, string_id_new("approximate_specular_type"), specular_type, true);
}

bool c_render_method_shader::find_parameter_indices(c_render_method_shader const *shader,
    long const *names, long const *types, long count, long *indices)
{
    bool result = true;
    for (long i = 0; i < count; ++i)
    {
        indices[i] = shader->find_parameter_index(names[i], types[i]);
        result = result && indices[i] != NONE;
    }
    return result;
}

long find_specular_curve_parameter_indices(c_render_method_shader const *shader, long *curve_index,
    long capacity, long indices[], long names[], long types[])
{
    long count = 0;
    *curve_index = shader->find_parameter_index(string_id_new("specular_color_by_angle"), 1);
    long parameter_types[] = { 1, 1, 2 };
    memcpy(types, parameter_types, sizeof(parameter_types));
    if (shader->test_category_option("material_model", "two_lobe_phong"))
    {
        long parameter_names[] = { string_id_new("normal_specular_tint"),
            string_id_new("glancing_specular_tint"), string_id_new("fresnel_curve_steepness") };
        count = 3;
        memcpy(names, parameter_names, count * sizeof(long));
        c_render_method_shader::find_parameter_indices(shader, names, types, count, indices);
    }
    if (shader->test_category_option("material_model", "cook_torrance") ||
        shader->test_category_option("material_model", "organism"))
    {
        long parameter_names[] = { string_id_new("specular_tint"),
            string_id_new("fresnel_color"), string_id_new("fresnel_curve_steepness") };
        count = 3;
        memcpy(names, parameter_names, count * sizeof(long));
        c_render_method_shader::find_parameter_indices(shader, names, types, count, indices);
    }
    return count;
}

bool c_render_method_shader::copy_across_specular_color_parameters(c_render_method_shader *shader, e_meta_parameter_direction direction)
{
    bool success = false;
    {
        long const k_parameter_count = 3;
        long parameter_count;
        long parameter_types[k_parameter_count];
        bool valid;
        {
            long indices[k_parameter_count];
            {
                long curve_parameter_index;
                long parameter_ids[k_parameter_count];
                parameter_count = find_specular_curve_parameter_indices(shader, &curve_parameter_index, k_parameter_count, indices, parameter_ids, parameter_types);
                valid = parameter_count > 0 && curve_parameter_index != NONE;
                if (direction == _to_roughness)
                {
                    valid = false;
                    for (long i = 0; i < parameter_count; ++i)
                        valid = valid || indices[i] != NONE;
                }
                if (valid)
                {
                    if (direction == _to_roughness && curve_parameter_index == NONE)
                    {
                        curve_parameter_index = shader->add_parameter();
                        s_render_method_parameter *new_parameter = shader->get_parameter_modifiable(curve_parameter_index);
                        new_parameter->name = string_id_new("specular_color_by_angle");
                        new_parameter->type = 1;
                        tag_block_resize(&new_parameter->animated_parameters, 1);
                        s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                            tag_block_get_element_with_size(&new_parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                        c_function_definition_editor editor(&animated->function);
                        animated->type = 1;
                        editor.set_function_type(c_function_definition::_function_type_exponent);
                        editor.set_exponent(0, 5.0f);
                        editor.set_color_graph_type(c_function_definition::_color_graph_two_colors);
                        editor.set_color(0, 0xFFFFFFFF);
                        editor.set_color(1, 0xFFFFFFFF);
                        editor.set_color(2, 0xFFFFFFFF);
                        editor.set_color(3, 0xFFFFFFFF);
                    }
                    s_render_method_parameter *curve = shader->get_parameter_modifiable(curve_parameter_index);
                    if (curve->animated_parameters.count > 0)
                    {
                        s_render_method_animated_parameter *animated_curve = static_cast<s_render_method_animated_parameter *>(
                            tag_block_get_element_with_size(&curve->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                        c_function_definition_editor function_editor(&animated_curve->function);
                        if (function_editor.get_function_type() != c_function_definition::_function_type_exponent &&
                            function_editor.get_function_type() != c_function_definition::_function_type_identity)
                            function_editor.set_function_type(c_function_definition::_function_type_exponent);

                        for (long i = 0; i < parameter_count; ++i)
                        {
                            if (indices[i] == NONE && direction == _to_power)
                            {
                                indices[i] = shader->add_parameter();
                                s_render_method_parameter *parameter = shader->get_parameter_modifiable(indices[i]);
                                parameter->name = parameter_ids[i];
                                parameter->type = parameter_types[i];
                            }
                        }

                        for (long i = 0; i < parameter_count; ++i)
                        {
                            if (indices[i] != NONE)
                            {
                                s_render_method_parameter *parameter = shader->get_parameter_modifiable(indices[i]);
                                switch (i)
                                {
                                case 0:
                                {
                                    tag_block_resize(&parameter->animated_parameters, 1);
                                    s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                                        tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                                    c_function_definition_editor editor(&animated->function);
                                    if (direction == _to_power)
                                    {
                                        editor.set_function_type(c_function_definition::_function_type_constant);
                                        animated->type = 1;
                                        editor.set_color_graph_type(c_function_definition::_color_graph_one_color);
                                        editor.set_color(0, function_editor.get_color(0));
                                    }
                                    else
                                    {
                                        function_editor.set_color_graph_type(c_function_definition::_color_graph_two_colors);
                                        function_editor.set_color(0, editor.get_color(0));
                                    }
                                    break;
                                }
                                case 1:
                                {
                                    tag_block_resize(&parameter->animated_parameters, 1);
                                    s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                                        tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                                    c_function_definition_editor editor(&animated->function);
                                    if (direction == _to_power)
                                    {
                                        editor.set_function_type(c_function_definition::_function_type_constant);
                                        animated->type = 1;
                                        editor.set_color_graph_type(c_function_definition::_color_graph_one_color);
                                        editor.set_color(0, function_editor.get_color(1));
                                    }
                                    else
                                    {
                                        function_editor.set_color_graph_type(c_function_definition::_color_graph_two_colors);
                                        function_editor.set_color(1, editor.get_color(0));
                                    }
                                    break;
                                }
                                case 2:
                                    if (direction == _to_power)
                                    {
                                        tag_block_resize(&parameter->animated_parameters, 1);
                                        s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                                            tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                                        c_function_definition_editor editor(&animated->function);
                                        parameter->real_value = animated_curve->function.get_exponent();
                                        animated->type = 0;
                                        editor.set_function_type(c_function_definition::_function_type_constant);
                                        editor.set_constant(0, animated_curve->function.get_exponent());
                                    }
                                    else
                                    {
                                        animated_curve->function.set_exponent(parameter->real_value);
                                        if (parameter->animated_parameters.count > 0)
                                        {
                                            s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                                                tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                                            c_function_definition_editor editor(&animated->function);
                                            function_editor.set_exponent(0, editor.evaluate_scalar(0.0f, 1.0f));
                                        }
                                    }
                                    break;
                                }
                                success = true;
                            }
                        }
                    }
                }
            }
        }
    }
    return success;
}

void multiply_out_specular_coefficient(c_render_method_shader *shader, long shader_index)
{
    s_render_method_parameter *specular_parameter;
    long index = shader->find_parameter_index(string_id_new("specular_coefficient"), 2);
    if (index != NONE)
    {
        long const k_parameter_count = 3;
        long names[k_parameter_count] = { string_id_new("analytical_specular_contribution"),
            string_id_new("area_specular_contribution"), string_id_new("environment_map_specular_contribution") };
        long parameter_types[k_parameter_count] = { 2, 2, 2 };
        float defaults[k_parameter_count] = { 0.5f, 0.5f, 0.0f };
        long contribution_indices[k_parameter_count];
        c_render_method_shader::find_parameter_indices(shader, names, parameter_types, k_parameter_count, contribution_indices);

        specular_parameter = shader->get_parameter_modifiable(index);
        if (specular_parameter->animated_parameters.count > 0)
        {
            s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                tag_block_get_element_with_size(&specular_parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
            c_function_definition_editor editor(&animated->function);
            float value = editor.evaluate_scalar(1.0f, 1.0f);
            for (long i = 0; i < k_parameter_count; ++i)
            {
                if (contribution_indices[i] == NONE)
                {
                    contribution_indices[i] = c_render_method_shader::copy_or_create_parameter(shader, index, names[i], parameter_types[i], NULL);
                    shader_set_real_parameter(shader, shader_index, contribution_indices[i], defaults[i]);
                }
                shader_scale_real_parameter(shader, shader_index, contribution_indices[i], value);
            }
            editor.set_function_type(c_function_definition::_function_type_constant);
            editor.set_constant(0, 1.0f);
        }
    }
}

void fix_real_paramter_animation_block(c_render_method_shader *shader, char const *name)
{
    long index = shader->find_parameter_index(string_id_new(name), 2);
    if (index != NONE)
    {
        s_render_method_parameter *parameter = shader->get_parameter_modifiable(index);
        if (parameter->animated_parameters.count <= 0)
        {
            tag_block_resize(&parameter->animated_parameters, 1);
            s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
            c_function_definition_editor editor(&animated->function);
            animated->type = 0;
            editor.set_function_type(c_function_definition::_function_type_constant);
            editor.set_constant(0, parameter->real_value);
        }
    }
}

bool c_render_method_shader::postprocess_shader(long index, void *block, bool for_editor)
{
    c_render_method_shader *shader = static_cast<c_render_method_shader *>(block);
    version_update(index, shader);
    if (!for_editor)
    {
        tag_block_resize(&shader->postprocess, 0);
        tag_block_resize(&shader->postprocess, 1);
        shader->get_postprocess_definition()->flags = 0;
        if (resolve_tag_reference_tracked(index, &shader->definition))
        {
            c_render_method_definition const *definition = c_render_method_definition::get(shader->definition.index);
            c_render_method const *reference = shader->get_reference_shader(tag_get_group_tag(index), for_editor);
            shader->fix_template_options(definition, reference, false);
            shader->append_parameters_from_reference_shader(reference);
            if ((shader->material_name == 0 || shader->material_name == -1) &&
                shader->get_reference_shader('rmsh', false))
            {
                c_render_method_shader const *source = get(shader->reference_shader.index);
                if (source)
                    shader->material_name = source->material_name;
            }
            copy_across_specular_color_parameters(shader, _to_power);
            copy_across_power_to_roughness(shader, _to_power);
            update_approximate_specular_type(shader);
        }
    }
    return true;
}

bool c_render_method_shader_decal::postprocess_shader(long index, void *block, bool for_editor)
{
    c_render_method_shader_decal *shader = static_cast<c_render_method_shader_decal *>(block);
    if (!for_editor && resolve_tag_reference_tracked(index, &shader->definition))
    {
        c_render_method_definition const *definition = c_render_method_definition::get(shader->definition.index);
        c_render_method const *reference = shader->get_reference_shader('rmd ', for_editor);
        shader->fix_template_options(definition, reference, false);
        shader->append_parameters_from_reference_shader(reference);
        bool has_specular = !shader->test_category_option("specular", "leave");
        float multiplier = 1.0f;
        if (has_specular)
        {
            s_render_method_parameter *parameter = NULL;
            long parameter_index = shader->find_parameter_index(string_id_new("specular_multiplier"), 2);
            if (NONE != parameter_index)
                parameter = shader->get_parameter_modifiable(parameter_index);
            if (parameter)
                multiplier = shader_parameter_get_real_value(parameter);
        }
        shader->specular_multiplier = real_alpha_to_pixel32(real_pin_0_1(multiplier));
    }
    return true;
}

void c_render_method_shader_water::version_update(long shader_index, c_render_method_shader_water *shader)
{
    switch (shader->version)
    {
    case 0:
        {
            long index = shader->find_parameter_index(string_id_new("water_murkiness"), 2);
            if (index != NONE)
            {
                s_render_method_parameter *parameter = shader->get_parameter_modifiable(index);
                parameter->real_value *= 1.44269504f;
                {
                    tag_block_resize(&parameter->animated_parameters, 1);
                    s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                        tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                    c_function_definition_editor editor(&animated->function);
                    animated->type = 0;
                    float factor = editor.evaluate_scalar(1.0f, 1.0f);
                    editor.set_function_type(c_function_definition::_function_type_constant);
                    editor.set_constant(0, factor * 1.44269504f);
                }
            }
            shader->version = 1;
        }
        break;
    }
}

bool c_render_method_shader_water::postprocess_shader(long index, void *block, bool for_editor)
{
    c_render_method_shader_water *shader = static_cast<c_render_method_shader_water *>(block);
    version_update(index, shader);
    return true;
}

#define RENDER_METHOD_TYPES_FILE "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render_methods\\render_method_types.cpp"

void c_render_method_shader::version_update(long shader_index, c_render_method_shader *shader)
{
    switch (shader->version)
    {
    case 0:
        if (shader->get_option_count() >= 5 && shader->get_selected_option(4) == 7)
        {
            float roughness = 1.0f;
            {
                long index = shader->find_parameter_index(string_id_new("roughness"), 2);
                if (index != NONE)
                {
                    s_render_method_parameter *parameter = shader->get_parameter_modifiable(index);
                    roughness = shader_parameter_get_real_value(parameter);
                }
            }
            float scale = roughness * roughness * roughness * roughness * (k_pi * k_pi);
            {
                long contribution_index = shader->find_parameter_index(string_id_new("analytical_specular_contribution"), 2);
                if (contribution_index != NONE)
                {
                    s_render_method_parameter *parameter = shader->get_parameter_modifiable(contribution_index);
                    parameter->real_value *= scale;
                    if (parameter->animated_parameters.count > 0)
                    {
                        s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                            tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                        animated->function.rescale(scale);
                    }
                }
            }
        }
        shader->version = 1;
    case 1:
        resolve_tag_reference_tracked(shader_index, &shader->definition);
        if (shader->test_category_option("material_model", "single_lobe_phong"))
            shader->set_category_option("material_model", "two_lobe_phong");
        if (shader->test_category_option("material_model", "hair"))
            shader->set_category_option("material_model", "none");
        copy_across_specular_color_parameters(shader, _to_roughness);
        copy_across_power_to_roughness(shader, _to_roughness);
        shader->version = 2;
    case 2:
        {
            multiply_out_specular_coefficient(shader, shader_index);
            long scale_parameter_index = shader->find_parameter_index(string_id_new("env_roughness_scale"), 2);
            long source_index = shader->find_parameter_index(string_id_new("roughness"), 2);
            if (scale_parameter_index != NONE && source_index != NONE)
            {
                long destination_index;
                s_render_method_parameter *scale;
                s_render_method_parameter *roughness_parameter;
                float scaled_roughness;
                float roughness;
                {
                    long offset_name = string_id_new("env_roughness_offset");
                    destination_index = shader->find_parameter_index(offset_name, 2);
                    if (NONE == destination_index)
                        destination_index = shader->add_parameter();
                    scale = shader->get_parameter_modifiable(scale_parameter_index);
                    roughness_parameter = shader->get_parameter_modifiable(source_index);
                    roughness = roughness_parameter->real_value;
                    if (roughness_parameter->animated_parameters.count > 0)
                    {
                        s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                            tag_block_get_element_with_size(&roughness_parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                        c_function_definition_editor editor(&animated->function);
                        assert_decomp(0 == roughness, RENDER_METHOD_TYPES_FILE, 1048);
                        roughness = editor.evaluate_scalar(1.0f, 1.0f);
                    }
                    s_render_method_parameter *parameter = shader->get_parameter_modifiable(destination_index);
                    parameter->name = offset_name;
                    parameter->type = 2;
                    scaled_roughness = scale->real_value * roughness;
                    parameter->real_value = (scaled_roughness - roughness) / 2.0f + 0.5f;
                }
            }
            shader->version = 3;
        }
    case 3:
        {
            long source_index = shader->find_parameter_index(string_id_new("roughness"), 2);
            long index = shader->find_parameter_index(string_id_new("analytical_roughness"), 2);
            if (index == NONE && source_index != NONE)
            {
                s_render_method_parameter *roughness_parameter;
                long name = string_id_new("analytical_roughness");
                {
                    index = shader->add_parameter();
                    s_render_method_parameter *analytical_parameter = shader->get_parameter_modifiable(index);
                    roughness_parameter = shader->get_parameter_modifiable(source_index);
                    float roughness = roughness_parameter->real_value;
                    if (roughness_parameter->animated_parameters.count > 0)
                    {
                        s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                            tag_block_get_element_with_size(&roughness_parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                        c_function_definition_editor editor(&animated->function);
                        assert_decomp(0 == roughness, RENDER_METHOD_TYPES_FILE, 1085);
                        roughness = editor.evaluate_scalar(1.0f, 1.0f);
                    }
                    analytical_parameter->name = name;
                    analytical_parameter->type = 2;
                    analytical_parameter->real_value = roughness;
                    {
                        tag_block_resize(&analytical_parameter->animated_parameters, 1);
                        s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                            tag_block_get_element_with_size(&analytical_parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                        c_function_definition_editor editor(&animated->function);
                        animated->type = 0;
                        editor.set_function_type(c_function_definition::_function_type_constant);
                        editor.set_constant(0, roughness);
                    }
                }
            }
            shader->version = 4;
        }
    case 4:
        {
            long index = shader->find_parameter_index(string_id_new("area_specular_contribution"), 2);
            if (index != NONE)
            {
                s_render_method_parameter *parameter = shader->get_parameter_modifiable(index);
                parameter->real_value /= k_pi;
                {
                    tag_block_resize(&parameter->animated_parameters, 1);
                    s_render_method_animated_parameter *animated = static_cast<s_render_method_animated_parameter *>(
                        tag_block_get_element_with_size(&parameter->animated_parameters, 0, sizeof(s_render_method_animated_parameter)));
                    c_function_definition_editor editor(&animated->function);
                    animated->type = 0;
                    float value = editor.evaluate_scalar(1.0f, 1.0f);
                    editor.set_function_type(c_function_definition::_function_type_constant);
                    editor.set_constant(0, value / k_pi);
                }
            }
            shader->version = 5;
        }
    case 5:
        update_mip_bias(shader);
        shader->version = 6;
    case 6:
    case 7:
        update_misc_category(shader);
        shader->version = 8;
    case 8:
        fix_real_paramter_animation_block(shader, "analytical_roughness");
        fix_real_paramter_animation_block(shader, "env_roughness_offset");
        shader->version = 9;
        break;
    }
}

#undef RENDER_METHOD_TYPES_FILE
