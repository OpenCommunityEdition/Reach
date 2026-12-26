#pragma once
#ifndef __CAMERA_FX_SETTINGS_H__
#define __CAMERA_FX_SETTINGS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_camera_fx_values
{
public:
    float get_render_exposure(void);

private:
    unsigned long m_storage[0x15C / sizeof(unsigned long)];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CAMERA_FX_SETTINGS_H__

