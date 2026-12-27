#ifndef __STATIC_DATA_REFERENCE_COMPONENT_H__
#define __STATIC_DATA_REFERENCE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

#include "omaha\interface\components\static_data_local_component.h"

class c_static_data_reference_component : public c_static_data_base_component
{
public:
    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * source);
    static void destroy(c_cui_component * component);

    c_static_data_reference_component(void);

    s_tag_reference const * get_static_data_reference() const;


    void set_static_data_reference(s_tag_reference const * static_data_reference)
    {
        assert_decomp(
            static_data_reference,
            "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\static_data_reference_component.h",
            40);
        m_reference = *static_data_reference;
    }

protected:
    c_static_data_reference_component(c_static_data_reference_component const & other);

private:
    s_tag_reference m_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STATIC_DATA_REFERENCE_COMPONENT_H__

