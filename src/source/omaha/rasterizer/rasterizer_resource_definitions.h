#pragma once
#ifndef __RASTERIZER_RESOURCE_DEFINITIONS_H__
#define __RASTERIZER_RESOURCE_DEFINITIONS_H__

/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include "omaha\math\real_math.h"

/* ---------- constants */

enum e_vertex_type
{
	_vertex_type_world = 0,
	_vertex_type_rigid = 1,
	_vertex_type_skinned = 2,
	_vertex_type_particle_model = 3,
	_vertex_type_flat_world = 4,
	_vertex_type_flat_rigid = 5,
	_vertex_type_flat_skinned = 6,
	_vertex_type_screen = 7,
	_vertex_type_debug = 8,
	_vertex_type_transparent = 9,
	_vertex_type_particle = 10,
	_vertex_type_contrail = 11,
	_vertex_type_light_volume = 12,
	_vertex_type_chud_simple = 13,
	_vertex_type_chud_fancy = 14,
	_vertex_type_decorator = 15,
	_vertex_type_tiny_position_only = 16,
	_vertex_type_patchy_fog = 17,
	_vertex_type_water = 18,
	_vertex_type_ripple = 19,
	_vertex_type_implicit_geometry = 20,
	_vertex_type_beam = 21,
	_vertex_type_rigid_compressed = 28,
	_vertex_type_rigid_compressed_position = 28,
	_vertex_type_skinned_compressed_position = 29,
	k_number_of_vertex_types = 31,
};

enum e_lighting_vertex_types
{
	_lighting_vertex_none = 0,
	_lighting_vertex_vert_color = 1,
	_lighting_vertex_lightmap_uv = 2,
	_lighting_vertex_per_vertex_lightprobe = 3,
	k_number_of_lighting_vertex_types = 4,
};

enum e_transfer_vector_vertex_types
{
	_transfer_vertex_none = 0,
	_transfer_prt_ambient_only = 1,
	_transfer_prt_linear = 2,
	_transfer_prt_quadratic = 3,
	k_number_of_transfer_vertex_types = 4,
};

enum e_explicit_vertex_type
{
	k_number_of_explicit_vertex_types = 3,
};

/* ---------- definitions */

struct s_raw_vertex;

class c_vertex_declaration_table
{
public:
	static D3DVERTEXELEMENT9 explicit_vertex_decls[k_number_of_explicit_vertex_types][64];
	static D3DVERTEXELEMENT9 base_vertex_decls[k_number_of_vertex_types][64];
	static D3DVERTEXELEMENT9 lighting_vertex_decls[k_number_of_lighting_vertex_types][64];
	static D3DVERTEXELEMENT9 transfer_vertex_decls[k_number_of_transfer_vertex_types][64];

	static bool initialize_vertex_declarations(void);
	static bool release_vertex_declarations(void);
	static D3DVertexDeclaration * get_d3d_vertex_declaration(
		e_vertex_type base_vertex_type,
		e_lighting_vertex_types lighting_vertex_type,
		e_transfer_vector_vertex_types transfer_vertex_type);
	static bool set(e_vertex_type vertex_type, e_transfer_vector_vertex_types prt_vertex_type, long entry_point);
	static bool set_explicit(e_explicit_vertex_type explicit_vertex_type);
	static D3DVertexDeclaration * get_d3d_vertex_declaration_by_entry_point(
		e_vertex_type vertex_type,
		e_transfer_vector_vertex_types prt_vertex_type,
		long entry_point);
	static long calculate_stride(long vb_type, long vertex_type);

private:
	static void concat_decl(
		D3DVERTEXELEMENT9 * const dest,
		D3DVERTEXELEMENT9 const * const base_decl,
		D3DVERTEXELEMENT9 const * const lighting_decl,
		D3DVERTEXELEMENT9 const * const transfer_decl);

	static D3DVertexDeclaration * m_explicit_vertex_declarations[k_number_of_explicit_vertex_types];
	static D3DVertexDeclaration * m_vertex_declarations[k_number_of_vertex_types][k_number_of_lighting_vertex_types][k_number_of_transfer_vertex_types];
};

class c_vertex_buffer_resource
{
public:
	c_vertex_buffer_resource(void);
	bool create(long num_of_vertices, long vertex_stride);
	bool release(void);
	bool lock(unsigned char * * data_ptr);
	void unlock(void);
	static c_vertex_buffer_resource * clone(void);
	bool set_stream_source(unsigned long stream_number);
	static void copy_data_from_raw_vertices(s_raw_vertex * raw_vertices, long vb_type, long vertex_type);

private:
	D3DVertexBuffer * m_d3d_vertex_buffer_ptr;
	long m_num_of_vertices;
	long m_vertex_stride;
};

class c_rasterizer_resource_factory
{
public:
	static bool create_vertex_buffer_resource(c_vertex_buffer_resource * vertex_buffer, long vert_count, long stride);
};

/* ---------- prototypes */

extern void populate_stream_strides(
	e_vertex_type vertex_type,
	e_transfer_vector_vertex_types prt_vertex_type,
	long entry_point,
	unsigned long * const stream_strides);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_RESOURCE_DEFINITIONS_H__
