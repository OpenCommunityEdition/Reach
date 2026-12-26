#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\game_option_component_base.cpp"
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

/* ---------- headers */

#include "interfacelib\game_option_component_base.h"

#include "omaha\game\game_engine_variant.h"
#include "omaha\interface\components\game_settings_pipe_component.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_game_option_component_base::get_option_current_value_index(void) const
{
	long value_index = -1;
	c_game_settings_pipe_component *game_settings_pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
	c_game_settings_pipe *game_settings_pipe = game_settings_pipe_component ? game_settings_pipe_component->get_pipe() : NULL;
	c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;
	c_game_engine_custom_variant const *custom_game_variant = (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom) ? game_variant->get_custom_variant() : NULL;

	if (custom_game_variant)
	{
		s_user_defined_option const *option = NULL;
		if (m_option_index >= 0 && m_option_index < custom_game_variant->user_defined_option_count())
		{
			option = custom_game_variant->get_user_defined_option(m_option_index);
		}

		if (option)
		{
			if (option->is_ranged_option)
			{
				long value = custom_game_variant->get_user_defined_option_value(m_option_index);
				value_index = value - option->values[0].value;
			}
			else
			{
				value_index = custom_game_variant->get_user_defined_option_value_index(m_option_index);
			}
		}
	}

	return value_index;
}

void c_game_option_component_base::set_option_current_value_index(long value_index)
{
	c_game_settings_pipe_component *game_settings_pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
	c_game_settings_pipe *game_settings_pipe = game_settings_pipe_component ? game_settings_pipe_component->get_pipe() : NULL;
	c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;
	c_game_engine_custom_variant const *custom_game_variant = (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom) ? game_variant->get_custom_variant() : NULL;

	if (custom_game_variant)
	{
		s_user_defined_option const *option = NULL;
		if (m_option_index >= 0 && m_option_index < custom_game_variant->user_defined_option_count() && !custom_game_variant->is_user_defined_option_locked(m_option_index))
		{
			option = custom_game_variant->get_user_defined_option(m_option_index);
		}

		if (option)
		{
			c_game_variant edited_game_variant;
			edited_game_variant.copy_from_unsafe(game_settings_pipe->get_edited_game_variant());
			if (is_numeric_option())
			{
				long value = value_index + option->values[0].value;
				edited_game_variant.get_custom_variant_writeable()->set_user_defined_option_value(m_option_index, value);
			}
			else
			{
				edited_game_variant.get_custom_variant_writeable()->set_user_defined_option_value_index(m_option_index, value_index);
			}
			game_settings_pipe->set_edited_game_variant(&edited_game_variant);
		}
	}
}

long c_game_option_component_base::get_item_count(void) const
{
	return m_item_count;
}

wchar_t const * c_game_option_component_base::get_item_display_text(long item_index) const
{
	wchar_t const *result = NULL;
	if (!m_numeric_option && item_index >= 0 && item_index < m_item_names.count())
	{
		result = m_item_names[item_index];
	}
	return result;
}

wchar_t const * c_game_option_component_base::get_value_description(long item_index) const
{
	wchar_t const *result;
	if (item_index >= 0 && item_index < m_item_descriptions.count())
	{
		result = m_item_descriptions[item_index].get_string();
	}
	else
	{
		result = NULL;
	}
	return result;
}

long c_game_option_component_base::get_item_display_value(long item_index) const
{
	long value = -1;
	if (m_numeric_option)
	{
		c_game_settings_pipe_component *game_settings_pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
		c_game_settings_pipe *game_settings_pipe = game_settings_pipe_component ? game_settings_pipe_component->get_pipe() : NULL;
		c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;
		c_game_engine_custom_variant const *custom_game_variant = (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom) ? game_variant->get_custom_variant() : NULL;

		if (custom_game_variant)
		{
			s_user_defined_option const *option = NULL;
			if (m_option_index >= 0 && m_option_index < custom_game_variant->user_defined_option_count())
			{
				option = custom_game_variant->get_user_defined_option(m_option_index);
			}

			if (option)
			{
				value = option->values[0].value + item_index;
			}
		}
	}
	return value;
}

void c_game_option_component_base::do_update(c_cui_update_context *context)
{
	update_data();
}

/* ---------- private code */

void c_game_option_component_base::update_data(void)
{
	c_game_settings_pipe_component *game_settings_pipe_component = cui_dynamic_cast<c_game_settings_pipe_component *>(m_pipe_component);
	c_game_settings_pipe *game_settings_pipe = game_settings_pipe_component ? game_settings_pipe_component->get_pipe() : NULL;
	c_game_variant *game_variant = game_settings_pipe ? game_settings_pipe->get_edited_game_variant() : NULL;
	c_game_engine_custom_variant const *custom_game_variant = (game_variant && game_variant->get_game_engine_index() == _game_engine_type_custom) ? game_variant->get_custom_variant() : NULL;

	m_option_name.clear();
	m_item_names.clear();
	m_item_descriptions.clear();
	m_item_count = 0;

	if (custom_game_variant)
	{
		s_user_defined_option const *option = NULL;
		if (m_option_index >= 0 && m_option_index < custom_game_variant->user_defined_option_count())
		{
			option = custom_game_variant->get_user_defined_option(m_option_index);
		}

		if (option)
		{
			m_numeric_option = option->is_ranged_option;
			m_option_locked = custom_game_variant->is_user_defined_option_locked(m_option_index);
			m_option_name.set_utf8(custom_game_variant->get_string(option->name_string_index));
			m_option_description.set_utf8(custom_game_variant->get_string(option->description_string_index));

			if (m_numeric_option)
			{
				m_item_count = int_max(0, option->values[1].value - option->values[0].value);
			}
			else
			{
				m_item_count = option->values.count();
				for (long value_index = 0; value_index < option->values.count(); value_index++)
				{
					utf8 const *value_name = custom_game_variant->get_string(option->values[value_index].name_string_index);
					utf8 const *value_description = custom_game_variant->get_string(option->values[value_index].description_string_index);

					if (value_name && value_name->character != 0)
					{
						m_item_names.add_element().set_utf8(value_name);
					}
					else
					{
						m_item_names.add_element().print(L"%d", option->values[value_index].value);
					}
					m_item_descriptions.add_element().set_utf8(value_description ? value_description : reinterpret_cast<utf8 const *>(""));
				}
			}
		}
	}
}
