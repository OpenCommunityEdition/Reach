#pragma once
#ifndef __COLLISION_BSP_PHYSICS_DEFINITIONS_H__
#define __COLLISION_BSP_PHYSICS_DEFINITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "omaha\physics\collision_bsp_references.h"
#include "omaha\physics\havok_shapes.h"

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(void);
    int m_finishing;
};

class c_collision_geometry_shape : public hkpShapeCollection
{
public:
    enum e_collision_geometry_shape_type
    {
        _collision_geometry_shape_type_collision_bsp = 0
    };

    c_collision_geometry_shape(e_collision_geometry_shape_type type, c_collision_bsp_reference bsp,
        long region_index, long permutation_index, long model_index, float scale, bool in_tag,
        hkVector4 const * center, hkVector4 const * half_extents);
    c_collision_geometry_shape(hkFinishLoadedObjectFlag flag, c_collision_bsp_reference bsp);

    virtual int getNumChildShapes(void) const;
    virtual hkpShapeKey getFirstKey(void) const;
    virtual hkpShapeKey getNextKey(hkpShapeKey old_key) const;
    virtual unsigned long getCollisionFilterInfo(hkpShapeKey key) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, ShapeBuffer & buffer) const;

    hkVector4 m_aabb_center;
    hkVector4 m_aabb_half_extents;
    long m_model_index;
    c_collision_bsp_reference m_bsp;
    signed char m_bsp_index;
    signed char m_type;
    short m_region_index;
    float m_scale;
};

class c_mopp_bv_tree_shape : public hkpMoppBvTreeShape
{
public:
    c_mopp_bv_tree_shape(hkpShapeCollection const * collection, hkpMoppCode const * code, float scale, bool in_tag);
    c_mopp_bv_tree_shape(hkFinishLoadedObjectFlag flag, long user_data, hkpShapeCollection const * collection, hkpMoppCode const * code);

    // The current hkpMoppBvTreeShape declaration only covers hkpShape.
    unsigned char m_bvTreeType;
    hkpMoppCode const * m_code;
    unsigned char const * m_moppData;
    unsigned int m_moppDataSize;
    hkVector4 m_codeInfo;
    hkpSingleShapeContainer m_child;
    __declspec(align(16)) float m_scale;
};


extern hkFinishLoadedObjectFlag const finish_loaded_object_flag_get(bool finishing);

struct hkpMoppCodeReindexedTerminal;

class hkpMoppCompilerInput
{
public:
    hkpMoppCompilerInput(void);
    void setAbsoluteFitToleranceOfTriangles(float tolerance);

private:
    hkVector4 m_absoluteFitToleranceOfAxisAlignedTriangles;
    float m_relativeFitToleranceOfInternalNodes;
    float m_absoluteFitToleranceOfInternalNodes;
    float m_absoluteFitToleranceOfTriangles;
    bool m_useShapeKeys;
    bool m_enablePrimitiveSplitting;
    bool m_enableInterleavedBuilding;
    bool m_enablePrimitiveExtentCaching;
    bool m_enableChunkSubdivision;
};

class hkpMoppUtility
{
public:
    static hkpMoppCode * buildCode(hkpShapeContainer const * container, hkpMoppCompilerInput const & input, hkArray<hkpMoppCodeReindexedTerminal> * reindexed_terminals);
};


extern bool havok_mopp_code_definitions_append_mopp_code(struct s_tag_block * mopp_codes, hkpMoppCode const * code);
extern bool pointer_is_aligned(void const * pointer, long alignment_bits);


struct s_tag_block;

struct s_collision_bsp_physics_definition
{
    c_collision_geometry_shape collision_geometry_shape;
    c_mopp_bv_tree_shape mopp_bv_tree_shape;
};

extern bool collision_bsp_physics_build(s_collision_bsp_physics_definition * collision_bsp_physics_definition,
    bool build_mopp, long mopp_code_index, s_tag_block * mopp_codes, c_collision_bsp_reference bsp,
    float scale, long model_index);
extern bool collision_bsp_physics_fixup(s_collision_bsp_physics_definition * collision_bsp_physics_definition,
    long model_index, long mopp_code_index, s_tag_block * mopp_codes, c_collision_bsp_reference bsp);
extern void collision_bsp_physics_fixup(s_collision_bsp_physics_definition * collision_bsp_physics_definition,
    long model_index, hkpMoppCode const * mopp_code, c_collision_bsp_reference bsp);

#endif // __COLLISION_BSP_PHYSICS_DEFINITIONS_H__

