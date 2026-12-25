/* ---------- headers */

#include "omaha\rasterizer\rasterizer_resource_definitions.h"

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\math\real_value_compression.h"
#include "omaha\rasterizer\rasterizer_d3d_allocations.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_shaders.h"

#ifndef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_resource_definitions.cpp"
#endif

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

long real_point3d_to_d3d_decl_type(long decl_type, real_point3d const * point, void ** data);
long real_point2d_to_d3d_decl_type(long decl_type, real_point2d const * point, void ** data);
long pixel32_to_d3d_decl_type(long decl_type, unsigned long color, void ** data);
long node_indices_to_d3d_decl_type(long decl_type, unsigned char const * node_indices, void ** data);
long node_weights_to_d3d_decl_type(long decl_type, float const * node_weights, void ** data);

/* ---------- globals */

D3DVERTEXELEMENT9 c_vertex_declaration_table::explicit_vertex_decls[k_number_of_explicit_vertex_types][64] = {};
D3DVERTEXELEMENT9 c_vertex_declaration_table::base_vertex_decls[k_number_of_vertex_types][64] = {};
D3DVERTEXELEMENT9 c_vertex_declaration_table::lighting_vertex_decls[k_number_of_lighting_vertex_types][64] = {};
D3DVERTEXELEMENT9 c_vertex_declaration_table::transfer_vertex_decls[k_number_of_transfer_vertex_types][64] = {};

D3DVertexDeclaration * c_vertex_declaration_table::m_explicit_vertex_declarations[k_number_of_explicit_vertex_types] = {};
D3DVertexDeclaration * c_vertex_declaration_table::m_vertex_declarations[k_number_of_vertex_types][k_number_of_lighting_vertex_types][k_number_of_transfer_vertex_types] = {};

/* ---------- public code */

void c_vertex_declaration_table::concat_decl(
	D3DVERTEXELEMENT9 * const dest,
	D3DVERTEXELEMENT9 const * const base_decl,
	D3DVERTEXELEMENT9 const * const lighting_decl,
	D3DVERTEXELEMENT9 const * const transfer_decl)
{
	long master_index = 0;
	long index;

	index = 0;
	while (base_decl[index].Stream != 0xFF)
	{
		dest[master_index] = base_decl[index];
		index++;
		master_index++;
	}

	index = 0;
	while (lighting_decl[index].Stream != 0xFF)
	{
		dest[master_index] = lighting_decl[index];
		index++;
		master_index++;
	}

	index = 0;
	while (transfer_decl[index].Stream != 0xFF)
	{
		dest[master_index] = transfer_decl[index];
		index++;
		master_index++;
	}

	dest[master_index].Stream = 0xFF;
	dest[master_index].Offset = 0;
	dest[master_index].Type = D3DDECLTYPE_UNUSED;
	dest[master_index].Method = 0;
	dest[master_index].Usage = 0;
	dest[master_index].UsageIndex = 0;
}

bool c_vertex_declaration_table::initialize_vertex_declarations(void)
{
	bool status = true;

	if (c_rasterizer::get_device() != NULL)
	{
		for (long explicit_type = 0; explicit_type < k_number_of_explicit_vertex_types; explicit_type++)
		{
			m_explicit_vertex_declarations[explicit_type] = NULL;
			D3DVERTEXELEMENT9 * elements = explicit_vertex_decls[explicit_type];
			long hr = c_d3d_resource_allocator::create_vertex_declaration(elements, &m_explicit_vertex_declarations[explicit_type]);
			if (FAILED(hr))
			{
				status &= false;
			}
			else
			{
				status &= true;
			}
		}

		for (long base_vertex_type = 0; base_vertex_type < k_number_of_vertex_types; base_vertex_type++)
		{
			for (long lighting_vertex_type = 0; lighting_vertex_type < k_number_of_lighting_vertex_types; lighting_vertex_type++)
			{
				for (long transfer_vertex_type = 0; transfer_vertex_type < k_number_of_transfer_vertex_types; transfer_vertex_type++)
				{
					if (lighting_vertex_type != _lighting_vertex_none && transfer_vertex_type == _transfer_prt_quadratic)
					{
						m_vertex_declarations[base_vertex_type][lighting_vertex_type][transfer_vertex_type] = NULL;
						continue;
					}

					D3DVERTEXELEMENT9 elements[64];
					memset(elements, 0, sizeof(elements));
					concat_decl(
						elements,
						base_vertex_decls[base_vertex_type],
						lighting_vertex_decls[lighting_vertex_type],
						transfer_vertex_decls[transfer_vertex_type]);

					long hr = c_d3d_resource_allocator::create_vertex_declaration(
						elements,
						&m_vertex_declarations[base_vertex_type][lighting_vertex_type][transfer_vertex_type]);
					if (FAILED(hr))
					{
						status &= false;
					}
					else
					{
						status &= true;
					}
				}
			}
		}
	}

	return status;
}

bool c_vertex_declaration_table::release_vertex_declarations(void)
{
	bool status = true;

	for (long explicit_type = 0; explicit_type < k_number_of_explicit_vertex_types; explicit_type++)
	{
		if (m_explicit_vertex_declarations[explicit_type] != NULL)
		{
			long hr = c_d3d_resource_allocator::release_vertex_declaration(m_explicit_vertex_declarations[explicit_type]);
			m_explicit_vertex_declarations[explicit_type] = NULL;
			if (FAILED(hr))
			{
				status &= false;
			}
			else
			{
				status &= true;
			}
		}
	}

	for (long base_vertex_type = 0; base_vertex_type < k_number_of_vertex_types; base_vertex_type++)
	{
		for (long lighting_vertex_type = 0; lighting_vertex_type < k_number_of_lighting_vertex_types; lighting_vertex_type++)
		{
			for (long transfer_vertex_type = 0; transfer_vertex_type < k_number_of_transfer_vertex_types; transfer_vertex_type++)
			{
				if (m_vertex_declarations[base_vertex_type][lighting_vertex_type][transfer_vertex_type] != NULL)
				{
					long hr = c_d3d_resource_allocator::release_vertex_declaration(
						m_vertex_declarations[base_vertex_type][lighting_vertex_type][transfer_vertex_type]);
					m_vertex_declarations[base_vertex_type][lighting_vertex_type][transfer_vertex_type] = NULL;
					if (FAILED(hr))
					{
						status &= false;
					}
					else
					{
						status &= true;
					}
				}
			}
		}
	}

	return status;
}

D3DVertexDeclaration * c_vertex_declaration_table::get_d3d_vertex_declaration(
	e_vertex_type base_vertex_type,
	e_lighting_vertex_types lighting_vertex_type,
	e_transfer_vector_vertex_types transfer_vertex_type)
{
	assert_tag_debug_untracked_jul_11_2011(701, base_vertex_type >= 0 && base_vertex_type < k_number_of_vertex_types);
	assert_tag_debug_untracked_jul_11_2011(702, lighting_vertex_type >= 0 && lighting_vertex_type < k_number_of_lighting_vertex_types);
	assert_tag_debug_untracked_jul_11_2011(703, transfer_vertex_type >= 0 && transfer_vertex_type < k_number_of_transfer_vertex_types);

	return m_vertex_declarations[base_vertex_type][lighting_vertex_type][transfer_vertex_type];
}

bool c_vertex_declaration_table::set(
	e_vertex_type vertex_type,
	e_transfer_vector_vertex_types prt_vertex_type,
	long entry_point)
{
	bool result;
	{
		D3DVertexDeclaration * declaration = get_d3d_vertex_declaration_by_entry_point(vertex_type, prt_vertex_type, entry_point);
		result = true;
		long hr = c_rasterizer::get_device()->SetVertexDeclaration(declaration);
		if (FAILED(hr))
		{
			result = false;
		}
	}
	return result;
}

bool c_vertex_declaration_table::set_explicit(e_explicit_vertex_type explicit_vertex_type)
{
	bool result;
	{
		D3DVertexDeclaration * declaration = m_explicit_vertex_declarations[explicit_vertex_type];
		result = true;
		long hr = c_rasterizer::get_device()->SetVertexDeclaration(declaration);
		if (FAILED(hr))
		{
			result = false;
		}
	}
	return result;
}

void populate_stream_strides(
	e_vertex_type vertex_type,
	e_transfer_vector_vertex_types prt_vertex_type,
	long entry_point,
	unsigned long * const stream_strides)
{
	memset(stream_strides, 0, sizeof(unsigned long));

	unsigned long standard_index = c_rasterizer_shaders::get_stream_from_usage(_vertex_buffer_usage_standard);
	unsigned long prt_index = c_rasterizer_shaders::get_stream_from_usage(_vertex_buffer_usage_prt);
	unsigned long lightmap_index = c_rasterizer_shaders::get_stream_from_usage(_vertex_buffer_usage_lightmap_uv);

	assert_tag_debug_untracked_jul_11_2011(747, lightmap_index == c_rasterizer_shaders::get_stream_from_usage(_vertex_buffer_usage_vert_color));
	assert_tag_debug_untracked_jul_11_2011(748, standard_index < 6);
	assert_tag_debug_untracked_jul_11_2011(749, prt_index < 6);
	assert_tag_debug_untracked_jul_11_2011(750, lightmap_index < 6);

	stream_strides[standard_index] = c_vertex_declaration_table::calculate_stride(0, vertex_type);

	switch (entry_point)
	{
	case _entry_point_static_lighting_per_pixel:
	case _entry_point_lightmap_debug_mode:
	case _entry_point_static_lighting_per_pixel_18:
		stream_strides[lightmap_index] = c_vertex_declaration_table::calculate_stride(1, _lighting_vertex_lightmap_uv);
		stream_strides[prt_index] = 0;
		return;
		break;
	case _entry_point_static_lighting_per_vertex:
	case _entry_point_static_lighting_per_vertex_19:
		stream_strides[lightmap_index] = c_vertex_declaration_table::calculate_stride(1, _lighting_vertex_per_vertex_lightprobe);
		stream_strides[prt_index] = 0;
		return;
		break;
	case _entry_point_vertex_color_lighting:
		stream_strides[lightmap_index] = c_vertex_declaration_table::calculate_stride(1, _lighting_vertex_vert_color);
		stream_strides[prt_index] = 0;
		break;
	case _entry_point_static_lighting_prt_ambient:
	case _entry_point_static_lighting_prt_linear:
	case _entry_point_static_lighting_prt_quadratic:
	case _entry_point_active_camo:
	case _entry_point_static_lighting_prt_21:
		stream_strides[lightmap_index] = 0;
		stream_strides[prt_index] = c_vertex_declaration_table::calculate_stride(2, prt_vertex_type);
		break;
	case _entry_point_default:
	case _entry_point_albedo:
	case _entry_point_static_lighting_default:
	case _entry_point_static_lighting_sh:
	case _entry_point_dynamic_lighting:
	case _entry_point_shadow_generate:
	case _entry_point_shadow_apply:
	case _entry_point_water_tessellation:
	case _entry_point_water_shading:
	case _entry_point_dynamic_lighting_cinematic:
	case _entry_point_20:
		break;
	default:
		halt_tag_debug_untracked_jul_11_2011(802, "unreachable");
		break;
	}
}

D3DVertexDeclaration * c_vertex_declaration_table::get_d3d_vertex_declaration_by_entry_point(
	e_vertex_type vertex_type,
	e_transfer_vector_vertex_types prt_vertex_type,
	long entry_point)
{
	switch (entry_point)
	{
	case _entry_point_static_lighting_per_pixel:
	case _entry_point_lightmap_debug_mode:
	case _entry_point_static_lighting_per_pixel_18:
		return get_d3d_vertex_declaration(vertex_type, _lighting_vertex_lightmap_uv, _transfer_vertex_none);
		break;
	case _entry_point_static_lighting_per_vertex:
	case _entry_point_static_lighting_per_vertex_19:
		return get_d3d_vertex_declaration(vertex_type, _lighting_vertex_per_vertex_lightprobe, _transfer_vertex_none);
		break;
	case _entry_point_vertex_color_lighting:
		return get_d3d_vertex_declaration(vertex_type, _lighting_vertex_vert_color, _transfer_vertex_none);
		break;
	case _entry_point_static_lighting_prt_ambient:
	case _entry_point_static_lighting_prt_linear:
	case _entry_point_static_lighting_prt_quadratic:
	case _entry_point_active_camo:
	case _entry_point_static_lighting_prt_21:
	case _entry_point_static_lighting_prt_23:
		return get_d3d_vertex_declaration(vertex_type, _lighting_vertex_none, prt_vertex_type);
		break;
	case _entry_point_default:
	case _entry_point_albedo:
	case _entry_point_static_lighting_default:
	case _entry_point_static_lighting_sh:
	case _entry_point_dynamic_lighting:
	case _entry_point_shadow_generate:
	case _entry_point_shadow_apply:
	case _entry_point_water_tessellation:
	case _entry_point_water_shading:
	case _entry_point_dynamic_lighting_cinematic:
	case _entry_point_20:
	case _entry_point_22:
		return get_d3d_vertex_declaration(vertex_type, _lighting_vertex_none, _transfer_vertex_none);
		break;
	default:
		halt_tag_debug_untracked_jul_11_2011(859, "unreachable");
		return NULL;
	}
}

long c_vertex_declaration_table::calculate_stride(long vb_type, long vertex_type)
{
	D3DVERTEXELEMENT9 const * decls;

	if (vb_type == 0)
	{
		assert_tag_debug_untracked_jul_11_2011(869, VALID_INDEX(vertex_type, NUMBEROF(base_vertex_decls)));
		decls = base_vertex_decls[vertex_type];
	}
	else if (vb_type == 1)
	{
		assert_tag_debug_untracked_jul_11_2011(874, VALID_INDEX(vertex_type, NUMBEROF(lighting_vertex_decls)));
		decls = lighting_vertex_decls[vertex_type];
	}
	else
	{
		assert_tag_debug_untracked_jul_11_2011(879, VALID_INDEX(vertex_type, NUMBEROF(transfer_vertex_decls)));
		decls = transfer_vertex_decls[vertex_type];
	}

	long index = 0;
	long stride = 0;
	while (decls[index].Stream != 0xFF)
	{
		switch (decls[index].Type)
		{
		case D3DDECLTYPE_FLOAT1:
			stride += 4;
			break;
		case D3DDECLTYPE_FLOAT2:
			stride += 8;
			break;
		case D3DDECLTYPE_FLOAT3:
			stride += 12;
			break;
		case D3DDECLTYPE_FLOAT4:
			stride += 16;
			break;
		case D3DDECLTYPE_D3DCOLOR:
			stride += 4;
			break;
		case D3DDECLTYPE_SHORT2:
			stride += 4;
			break;
		case D3DDECLTYPE_SHORT4:
			stride += 8;
			break;
		case D3DDECLTYPE_UBYTE4:
		case D3DDECLTYPE_BYTE4N:
		case D3DDECLTYPE_UBYTE4N:
			stride += 4;
			break;
		case D3DDECLTYPE_SHORT2N:
		case D3DDECLTYPE_USHORT2N:
			stride += 4;
			break;
		case D3DDECLTYPE_SHORT4N:
		case D3DDECLTYPE_USHORT4N:
			stride += 8;
			break;
		case D3DDECLTYPE_UDEC3:
			stride += 4;
			break;
		case D3DDECLTYPE_UDEC4N:
		case D3DDECLTYPE_UHEND3N:
		case D3DDECLTYPE_HEND3N:
		case D3DDECLTYPE_UHEND3:
		case D3DDECLTYPE_HEND3:
		case D3DDECLTYPE_UDHEN3N:
		case D3DDECLTYPE_DHEN3N:
		case D3DDECLTYPE_UDHEN3:
		case D3DDECLTYPE_DHEN3:
			stride += 4;
			break;
		case D3DDECLTYPE_DEC3N:
			stride += 4;
			break;
		case D3DDECLTYPE_FLOAT16_2:
			stride += 4;
			break;
		case D3DDECLTYPE_FLOAT16_4:
			stride += 8;
			break;
		default:
			halt_tag_debug_untracked_jul_11_2011(967, "false");
			break;
		}
		index++;
	}
	return stride;
}

c_vertex_buffer_resource::c_vertex_buffer_resource(void)
{
	m_vertex_stride = 0;
	m_num_of_vertices = 0;
	m_d3d_vertex_buffer_ptr = NULL;
}

bool c_vertex_buffer_resource::create(long num_of_vertices, long vertex_stride)
{
	bool result = false;
	{
		long hr = c_d3d_resource_allocator::create_d3d_vertex_buffer(
			num_of_vertices * vertex_stride,
			c_rasterizer::get_managed_usage(),
			0,
			c_rasterizer::get_managed_pool_type(),
			&m_d3d_vertex_buffer_ptr,
			NULL);
		if (FAILED(hr))
		{
			generate_event(_event_error, "D3D Vertex Buffer Allocation Failed\n");
			result = false;
		}
		else
		{
			result = true;
		}
	}
	return result;
}

bool c_vertex_buffer_resource::release(void)
{
	bool result = false;
	{
		long hr = c_d3d_resource_allocator::release_d3d_vertex_buffer(m_d3d_vertex_buffer_ptr);
		if (FAILED(hr))
		{
			generate_event(_event_error, "D3D Vertex Buffer Release Failed\n");
			result = false;
		}
		else
		{
			result = true;
			m_d3d_vertex_buffer_ptr = NULL;
		}
	}
	return result;
}

bool c_vertex_buffer_resource::lock(unsigned char * * data_ptr)
{
	bool result = false;
	if (m_d3d_vertex_buffer_ptr != NULL)
	{
		long hr = m_d3d_vertex_buffer_ptr->Lock(0, 0, reinterpret_cast<void **>(data_ptr), 0);
		if (FAILED(hr))
		{
			generate_event(_event_error, "Vertex buffer can not be locked\n");
			result = false;
		}
		else
		{
			result = true;
		}
	}
	else
	{
		generate_event(_event_error, "Vertex buffer is not created or have already been released\n");
		result = false;
	}
	return result;
}

void c_vertex_buffer_resource::unlock(void)
{
	if (m_d3d_vertex_buffer_ptr != NULL)
	{
		m_d3d_vertex_buffer_ptr->Unlock();
	}
}

c_vertex_buffer_resource * c_vertex_buffer_resource::clone(void)
{
	return NULL;
}

bool c_vertex_buffer_resource::set_stream_source(unsigned long stream_number)
{
	bool result = false;
	if (m_d3d_vertex_buffer_ptr != NULL)
	{
		long hr = c_rasterizer::get_device()->SetStreamSource(stream_number, m_d3d_vertex_buffer_ptr, 0, m_vertex_stride);
		if (FAILED(hr))
		{
			generate_event(_event_error, "Set stream source failed\n");
			result = false;
		}
		else
		{
			result = true;
		}
	}
	else
	{
		generate_event(_event_error, "Vertex buffer is not created or have already been released\n");
		result = false;
	}
	return result;
}

long real_point3d_to_d3d_decl_type(long decl_type, real_point3d const * point, void ** data)
{
	long result = 0;

	switch (decl_type)
	{
	case D3DDECLTYPE_FLOAT3:
		*reinterpret_cast<real_point3d *>(*data) = *point;
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(real_point3d);
		result += sizeof(real_point3d);
		break;
	case D3DDECLTYPE_SHORT4N:
		*reinterpret_cast<short *>(*data) = compress_real_to_short_int16_clamp(point->x);
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(short);
		*reinterpret_cast<short *>(*data) = compress_real_to_short_int16_clamp(point->y);
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(short);
		*reinterpret_cast<short *>(*data) = compress_real_to_short_int16_clamp(point->z);
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(short);
		*reinterpret_cast<short *>(*data) = 0;
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(short);
		result += 8;
		break;
	case D3DDECLTYPE_USHORT4N:
		*reinterpret_cast<unsigned short *>(*data) = compress_real_to_word_int16_clamp(point->x);
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(unsigned short);
		*reinterpret_cast<unsigned short *>(*data) = compress_real_to_word_int16_clamp(point->y);
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(unsigned short);
		*reinterpret_cast<unsigned short *>(*data) = compress_real_to_word_int16_clamp(point->z);
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(unsigned short);
		*reinterpret_cast<unsigned short *>(*data) = 0;
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(unsigned short);
		result += 8;
		break;
	default:
		halt_tag_debug_untracked_jul_11_2011(1126, "unreachable");
		break;
	}

	return result;
}

long real_point2d_to_d3d_decl_type(long decl_type, real_point2d const * point, void ** data)
{
	long bytes_written = 0;
	void * dest = *data;

	switch (decl_type)
	{
	case D3DDECLTYPE_FLOAT2:
		{
			real * out = reinterpret_cast<real *>(dest);
			*out++ = point->x;
			*out++ = point->y;
			dest = out;
			bytes_written += 8;
		}
		break;
	case D3DDECLTYPE_SHORT2N:
		{
			short * out = reinterpret_cast<short *>(dest);
			*out++ = compress_real_to_short_int16_clamp(point->x);
			*out++ = compress_real_to_short_int16_clamp(point->y);
			dest = out;
			bytes_written += 4;
		}
		break;
	case D3DDECLTYPE_USHORT2N:
		{
			unsigned short * out = reinterpret_cast<unsigned short *>(dest);
			*out++ = compress_real_to_word_int16_clamp(point->x);
			*out++ = compress_real_to_word_int16_clamp(point->y);
			dest = out;
			bytes_written += 4;
		}
		break;
	default:
		halt_tag_debug_untracked_jul_11_2011(1169, "unreachable");
		break;
	}

	*data = dest;
	return bytes_written;
}

long pixel32_to_d3d_decl_type(long decl_type, unsigned long color, void ** data)
{
	assert_tag_debug_untracked_jul_11_2011(1211, data && *data);

	switch (decl_type)
	{
	case D3DDECLTYPE_D3DCOLOR:
		*reinterpret_cast<unsigned long *>(*data) = color;
		*data = reinterpret_cast<unsigned char *>(*data) + sizeof(unsigned long);
		break;
	default:
		halt_tag_debug_untracked_jul_11_2011(1218, "unreachable");
		break;
	}

	return 4;
}

long node_indices_to_d3d_decl_type(long decl_type, unsigned char const * node_indices, void ** data)
{
	long result = 0;
	unsigned long * out;

	assert_tag_debug_untracked_jul_11_2011(1231, node_indices);
	assert_tag_debug_untracked_jul_11_2011(1232, data && *data);

	switch (decl_type)
	{
	case D3DDECLTYPE_UBYTE4N:
	case D3DDECLTYPE_UBYTE4:
		{
			assert_tag_debug_untracked_jul_11_2011(1239, node_indices[0]!=NONE);
			out = reinterpret_cast<unsigned long *>(*data);
			unsigned long packed =
				node_indices[0]
				+ ((node_indices[1] == 0xFF ? 0 : node_indices[1]) << 8)
				+ ((node_indices[2] == 0xFF ? 0 : node_indices[2]) << 16)
				+ ((node_indices[3] == 0xFF ? 0 : node_indices[3]) << 24);
			*out++ = packed;
			*data = out;
			result = 4;
		}
		break;
	default:
		halt_tag_debug_untracked_jul_11_2011(1256, "unreachable");
		break;
	}

	return result;
}

long node_weights_to_d3d_decl_type(long decl_type, float const * node_weights, void ** data)
{
	assert_tag_debug_untracked_jul_11_2011(1267, node_weights);
	assert_tag_debug_untracked_jul_11_2011(1268, data && *data);

	long result = 0;
	unsigned long * out;

	switch (decl_type)
	{
	case D3DDECLTYPE_UBYTE4N:
	case D3DDECLTYPE_UBYTE4:
		{
			out = reinterpret_cast<unsigned long *>(*data);
			unsigned long packed =
				compress_real_to_int8_clamp(node_weights[0])
				+ (compress_real_to_int8_clamp(node_weights[1]) << 8)
				+ (compress_real_to_int8_clamp(node_weights[2]) << 16)
				+ (compress_real_to_int8_clamp(node_weights[3]) << 24);
			*out++ = packed;
			*data = out;
			result = 4;
		}
		break;
	default:
		halt_tag_debug_untracked_jul_11_2011(1291, "unreachable");
		break;
	}

	return result;
}

void c_vertex_buffer_resource::copy_data_from_raw_vertices(s_raw_vertex * raw_vertices, long vb_type, long vertex_type)
{
}

bool c_rasterizer_resource_factory::create_vertex_buffer_resource(c_vertex_buffer_resource * vertex_buffer, long vert_count, long stride)
{
	bool result = true;
	if (vertex_buffer != NULL)
	{
		result = vertex_buffer->create(vert_count, stride);
	}
	return result;
}
