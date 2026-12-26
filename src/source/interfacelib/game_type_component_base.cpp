#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\game_type_component_base.cpp"

/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "omaha\memory\wrapped_arrays.h"
#undef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include "interfacelib\game_type_component_base.h"

#include "blamlib\megalogamengine_loading.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\networking\logic\network_session_parameter_interface.h"
#include "omaha\toolbox\file_helpers.h"

/* ---------- public code */

void c_game_type_component_base::set_current_game_type_index(long index)
{
    if (index != m_current_game_type_index)
    {
        m_current_game_type_index = index;
        if (m_current_game_type_index >= 0 && m_current_game_type_index < m_game_types.count())
        {
            c_static_string<k_game_type_length_max> game_type;
            game_type.print("%S", m_game_types[m_current_game_type_index].get_string());
            megalogamengine_load_binary_game_engine_from_file(game_type);
        }
    }
}

wchar_t const * c_game_type_component_base::get_current_game_type_name(void) const
{
    c_game_variant const * game_variant = network_squad_session_get_game_variant();
    if (!game_variant || game_variant->get_game_engine_index() != _game_engine_type_megalogamengine)
        return NULL;

    c_game_engine_custom_variant const * custom_variant = game_variant->get_custom_variant();
    return custom_variant->get_name();
}

/* ---------- private code */

void c_game_type_component_base::update_data(void)
{
    s_file_reference file;
    file_reference_create_from_path(&file, k_megalogamengine_directory, true);
    m_game_types.clear();

    c_file_finder iterator(0, &file, "*.mglo");
    while (!m_game_types.full() && iterator.next(&file, NULL))
    {
        char file_name[256];
        file_reference_get_name(&file, 4, file_name);
        m_game_types.add_element().print(L"%S", file_name);
    }
}
