#pragma once
#ifndef __DETAIL_OBJECT_DEFINITIONS_H__
#define __DETAIL_OBJECT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    DETAIL_OBJECT_COLLECTION_TAG = 'dobc',
    MAXIMUM_DETAIL_OBJECT_LAYERS_PER_STRUCTURE = 32
};

/* ---------- definitions */

struct bitmap_group;
struct scenario;

struct scenario_detail_object_collection_palette_entry
{
    s_tag_reference collection;
    unsigned char reserved_10[0x20];
};

struct detail_object_type_definition
{
    char name[32];
    unsigned char sequence_index;
    unsigned char flags;
    unsigned char first_sprite_index;
    unsigned char sprite_count;
    unsigned char unknown_24[0x60 - 0x24];
};

struct detail_object_collection_definition
{
    short collection_type;
    short flags;
    float global_z_offset;
    unsigned char reserved_08[0x34 - 0x08];
    s_tag_reference sprite_plate;
    s_tag_block types;
};

struct detail_object_cell
{
    unsigned char unknown_00[8];
    unsigned long valid_layers;
    long first_detail_object_index;
    long first_z_reference_vector_index;
    unsigned char unknown_14[0x20 - 0x14];
};

struct detail_object_z_reference_vector
{
    float x;
    float y;
    float z;
    float offset;
};

struct structure_detail_object_data
{
    s_tag_block cells;
    s_tag_block instances;
    s_tag_block counts;
    s_tag_block z_reference_vectors;
};

/* ---------- prototypes */

extern void postprocess_detail_objects(scenario * scenario_definition, structure_detail_object_data * data);
extern bool postprocess_detail_object_collection(long tag_index, bool for_editor);
extern bool postprocess_detail_object_type(bitmap_group * bitmap, detail_object_type_definition * type, char const ** error_string);

/* ---------- globals */

/* ---------- public code */

#endif // __DETAIL_OBJECT_DEFINITIONS_H__

