#ifndef __GAME_ENGINE_OPTION_H__
#define __GAME_ENGINE_OPTION_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_engine_option.h"

/* ---------- constants */

/* ---------- definitions */

// t_metadata describes one option:
//   t_storage_type: the type the option is stored as
//   t_return_type: the type the option is read and written as
//   t_interface_type: c_game_engine_option_real only, the enumeration that indexes values[]
//   k_minimum_value, k_maximum_value, k_default_value: the range and default of the stored value
//   values: c_game_engine_option_real only, the real value of each setting
//   get_name: the name the option is encoded with

template<typename t_metadata>
class c_game_engine_option
{
public:
    typedef typename t_metadata::t_storage_type t_storage_type;
    typedef typename t_metadata::t_return_type t_return_type;

    enum
    {
        k_value_count = t_metadata::k_maximum_value - t_metadata::k_minimum_value + 1,
    };

    void initialize(void)
    {
        assert_parameters_valid();
        m_value = static_cast<t_storage_type>(t_metadata::k_default_value);
    }

    char const * get_name(void) const
    {
        assert_parameters_valid();
        return t_metadata::get_name();
    }

    void encode(c_bitstream * packet) const
    {
        assert_parameters_valid();
        packet->write_valid_index<k_value_count>(get_name(), m_value - t_metadata::k_minimum_value);
    }

    void decode(c_bitstream * packet)
    {
        assert_parameters_valid();
        m_value = static_cast<t_storage_type>(packet->read_valid_index<k_value_count>(get_name()) + t_metadata::k_minimum_value);
    }

    t_return_type get_value(void) const
    {
        assert_parameters_valid();
#line 174
        assert_tag_debug_untracked_jul_11_2011(174, m_value==(t_storage_type)(t_return_type)m_value);
        return static_cast<t_return_type>(m_value);
    }

    t_storage_type & get_value_writeable(void)
    {
        assert_parameters_valid();
        return m_value;
    }

    void set_value(t_return_type value)
    {
        assert_parameters_valid();
#line 194
        assert_tag_debug_untracked_jul_11_2011(194, value==(t_return_type)(t_storage_type)value);
        m_value = static_cast<t_storage_type>(value);
        validate();
    }

    bool validate(void)
    {
        assert_parameters_valid();
        bool valid = true;
        if (m_value < t_metadata::k_minimum_value || m_value > t_metadata::k_maximum_value)
        {
            generate_event(_event_warning, "game_engine:option %s value %i out of range [%i,%i], defaulting to %i",
                get_name(), m_value, t_metadata::k_minimum_value, t_metadata::k_maximum_value, t_metadata::k_default_value);
            m_value = static_cast<t_storage_type>(t_metadata::k_default_value);
            valid = false;
        }
        return valid;
    }

protected:
    void assert_parameters_valid(void) const
    {
    }

    t_storage_type m_value;
};

template<typename t_metadata>
class c_game_engine_option_real :
    public c_game_engine_option<t_metadata>
{
public:
    typedef typename t_metadata::t_storage_type t_storage_type;
    typedef typename t_metadata::t_interface_type t_interface_type;

    enum
    {
        k_minimum_value = t_metadata::k_minimum_value,
        k_maximum_value = t_metadata::k_maximum_value,
    };

    float get_value(void) const
    {
        this->assert_parameters_valid();
        return t_metadata::values[this->m_value];
    }

    void set_value(float value)
    {
        this->assert_parameters_valid();
        long closest_index = NONE;
        float best_difference = k_real_max;
        for (long index = 0; index < c_game_engine_option<t_metadata>::k_value_count; index++)
        {
            float difference = fabs(t_metadata::values[index] - value);
            if (difference < best_difference)
            {
                closest_index = index;
                best_difference = difference;
            }
        }
        if (closest_index != NONE)
        {
            if (best_difference > k_real_epsilon)
            {
                float closest_value = t_metadata::values[closest_index];
                generate_event(_event_warning, "game_engine:option %s given value %.2f, closest match is %.2f", this->get_name(), value, closest_value);
            }
            this->m_value = static_cast<t_storage_type>(closest_index);
        }
        else
        {
            generate_event(_event_warning, "game_engine:option %s doesn't have any values, reverting to default...whatever that means", this->get_name());
            this->m_value = static_cast<t_storage_type>(t_metadata::k_default_value);
        }
    }

    t_interface_type get_value_direct(void) const
    {
        this->assert_parameters_valid();
#line 290
        assert_tag_debug_untracked_jul_11_2011(290, m_value==(t_storage_type)(t_interface_type)m_value);
        return static_cast<t_interface_type>(this->m_value);
    }

    void set_value_direct(t_interface_type value)
    {
        this->assert_parameters_valid();
#line 301
        assert_tag_debug_untracked_jul_11_2011(301, value==(t_interface_type)(t_storage_type)value);
        this->m_value = static_cast<t_storage_type>(value);
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __GAME_ENGINE_OPTION_H__
