#pragma once
#ifndef __EMBLEM_LIBRARY_H__
#define __EMBLEM_LIBRARY_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_groups.h"

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_front_emblem_primary_layer
{
    _front_emblem_primary_layer_foreground,
    _front_emblem_primary_layer_midground,
    k_front_emblem_primary_layer_count
};

/* ---------- definitions */

struct s_emblem_library
{
    enum e_front_emblem_primary_layer
    {
        _front_emblem_primary_layer_foreground,
        _front_emblem_primary_layer_midground,
        k_front_emblem_primary_layer_count
    };

    struct s_bitmap
    {
        long name;
        short bitmap_index;
        float gradient_size;

        static bool on_new(void * element);
    };

    struct s_transform
    {
        vector2d scale;
        vector2d shear;
        float rotation;
        vector2d translation;
        float expand_contract;
        float blur;

        bool on_new(void);
        void evaluate_and_append(vector4d * transform, float * blur, float * expand_contract);
    };

    struct s_shape
    {
        long name;
        short bitmap_index;
        short address_mode_x;
        short address_mode_y;
        s_transform transform;

        static bool on_new(void * element);
    };

    struct s_layer
    {
        short shape0;
        float multiplier0;
        s_transform transform0;
        short shape1;
        float multiplier1;
        s_transform transform1;

        bool on_new(void);
    };

    struct s_emblem_front
    {
        long name;
        s_layer layers[2];
        c_enum<e_front_emblem_primary_layer, char, 0, k_front_emblem_primary_layer_count> primary_layer;

        static bool on_new(void * element);
    };

    struct s_emblem_back
    {
        long name;
        s_layer layer;

        static bool on_new(void * element);
    };

    struct s_transform_descriptor
    {
        real_point2d origin;
        real_point2d x_axis;
        real_point2d y_axis;
        float expand_contract;
        float blur;

        void init(void);
        void append(s_transform const * transform);
        float generate(vector4d * transform, float * expand_contract, float * blur);
    };

    struct s_emblem_runtime
    {
        short bitmap0_index;
        short bitmap0_address_x;
        short bitmap0_address_y;
        short bitmap1_index;
        short bitmap1_address_x;
        short bitmap1_address_y;
        vector4d bitmap_transform[4];
        vector4d bitmap_params[2];

        void postprocess(s_emblem_library * library, s_layer * layer);
    };

    struct s_emblem_front_runtime
    {
        s_emblem_runtime layers[2];
        c_enum<e_front_emblem_primary_layer, char, 0, k_front_emblem_primary_layer_count> primary_layer;
    };

    unsigned short version;
    float bitmap_resolution;
    float antialias_sharpen;
    s_tag_reference emblem_bitmaps;
    s_tag_reference emblem_bitmaps_high_resolution;
    s_tag_block bitmaps;
    s_tag_block shapes;
    s_tag_block front_emblems;
    s_tag_block back_emblems;
    s_tag_block runtime_front;
    s_tag_block runtime_back;

    static bool on_new(void * element);
    static bool postprocess(long tag_index, void * element, bool for_editor);
    s_bitmap * get_bitmap(long index);
    s_shape * get_shape(long index);
    s_emblem_front * get_front_emblem(long index);
    s_emblem_back * get_back_emblem(long index);
    s_emblem_front_runtime const * get_runtime_front_emblem(long index) const;
    s_emblem_runtime const * get_runtime_back_emblem(long index) const;
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EMBLEM_LIBRARY_H__

