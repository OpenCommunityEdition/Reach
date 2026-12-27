/* ---------- headers */

#include "omaha\shader_compiler\shader_macros.h"

#include <stdio.h>
#include <string.h>
#include <xtl.h>
#include <d3dx9.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\rasterizer\rasterizer_resource_definitions.h"
#include "omaha\render_methods\render_method_definitions.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\tag_files\string_ids.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\shader_compiler\\shader_macros.cpp"

/* ---------- constants */

static char const * const k_entry_point_macro_names[] =
{
	"default",
	"albedo",
	"static_default",
	"static_per_pixel",
	"static_per_vertex",
	"static_sh",
	"static_prt_ambient",
	"static_prt_linear",
	"static_prt_quadratic",
	"dynamic_light",
	"shadow_generate",
	"shadow_apply",
	"active_camo",
	"lightmap_debug_mode",
	"static_per_vertex_color",
	"water_tessellation",
	"water_shading",
	"dynamic_light_cinematic",
	"single_pass_per_pixel",
	"single_pass_per_vertex",
	"single_pass_single_probe",
	"single_pass_single_probe_ambient",
	"imposter_static_sh",
	"imposter_static_prt_ambient",
	"default_ps",
	"albedo_ps",
	"static_default_ps",
	"static_per_pixel_ps",
	"static_per_vertex_ps",
	"static_sh_ps",
	"static_prt_ps",
	"static_prt_ps",
	"static_prt_ps",
	"dynamic_light_ps",
	"shadow_generate_ps",
	"shadow_apply_ps",
	"active_camo_ps",
	"lightmap_debug_mode_ps",
	"static_per_vertex_color_ps",
	"water_tessellation_ps",
	"water_shading_ps",
	"dynamic_light_cine_ps",
	"single_pass_per_pixel_ps",
	"single_pass_per_vertex_ps",
	"single_pass_single_probe_ps",
	"single_pass_single_probe_ambient_ps",
	"imposter_static_sh_ps",
	"imposter_static_prt_ps",
	"default_vs",
	"albedo_vs",
	"static_default_vs",
	"static_per_pixel_vs",
	"static_per_vertex_vs",
	"static_sh_vs",
	"static_prt_ambient_vs",
	"static_prt_linear_vs",
	"static_prt_quadratic_vs",
	"default_dynamic_light_vs",
	"shadow_generate_vs",
	"shadow_apply_vs",
	"active_camo_vs",
	"lightmap_debug_mode_vs",
	"static_per_vertex_color_vs",
	"water_tessellation_vs",
	"water_shading_vs",
	"default_dynamic_light_vs",
	"single_pass_per_pixel_vs",
	"single_pass_per_vertex_vs",
	"single_pass_single_probe_vs",
	"single_pass_single_probe_ambient_vs",
	"imposter_static_sh_vs",
	"imposter_static_prt_ambient_vs",
	"world",
	"rigid",
	"skinned",
	"particle_model",
	"flat_world",
	"flat_rigid",
	"flat_skinned",
	"screen",
	"debug",
	"transparent",
	"particle",
	"contrail",
	"light_volume",
	"chud_simple",
	"chud_fancy",
	"decorator",
	"tiny_position",
	"patchy_fog",
	"water",
	"ripple",
	"implicit",
	"beam",
	"world_tessellated",
	"rigid_tessellated",
	"skinned_tessellated",
	"shader_cache",
	"structure_instance_imposter",
	"object_imposter",
	"rigid_compressed",
	"skinned_compressed",
	"light_volume_precompiled",
	NULL,
};

static char const * const k_vertex_type_macro_names[k_number_of_vertex_types] =
{
	"s_world_vertex",
	"s_rigid_vertex",
	"s_skinned_vertex",
	"s_particle_model_vertex",
	"s_flat_world_vertex",
	"s_flat_rigid_vertex",
	"s_flat_skinned_vertex",
	"s_screen_vertex",
	"s_debug_vertex",
	"s_transparent_vertex",
	"s_particle_vertex",
	"s_contrail_vertex",
	"s_light_volume_vertex",
	"s_chud_vertex_simple",
	"s_chud_vertex_fancy",
	"s_decorator_vertex",
	"s_tiny_position_vertex",
	"s_patchy_fog_vertex",
	"s_water_vertex",
	"s_ripple_vertex",
	"s_implicit_vertex",
	"s_beam_vertex",
	"s_world_tessellated_vertex",
	"s_rigid_tessellated_vertex",
	"s_skinned_tessellated_vertex",
	"s_shader_cache_vertex",
	"s_instance_imposter_vertex",
	"s_object_imposter_vertex",
	"s_rigid_vertex",
	"s_skinned_vertex",
	"s_light_volume_pre_vertex",
};

static char const * const k_deform_macro_names[k_number_of_vertex_types] =
{
	"deform_world",
	"deform_rigid",
	"deform_skinned",
	"deform_particle_model",
	"deform_flat_world",
	"deform_flat_rigid",
	"deform_flat_skinned",
	"deform_screen",
	"deform_debug",
	"deform_transparent",
	"deform_particle",
	"deform_contrail",
	"deform_light_volume",
	"deform_chud_simple",
	"deform_chud_fancy",
	"deform_decorator",
	"deform_tiny_position",
	"deform_patchy_fog",
	"deform_water",
	"deform_vertex",
	"deform_implicit",
	"deform_beam",
	"deform_world_tessellated",
	"deform_rigid_tessellated",
	"deform_skinned_tessellated",
	"deform_shader_cache",
	"deform_instance_imposter",
	"deform_object_imposter",
	"deform_rigid",
	"deform_skinned",
	"deform_light_volume_precompiled",
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_macro_builder::build_options_macro(
	c_render_method_definition const * definition,
	void * macros_ptr,
	long macro_count,
	char * buffer,
	long buffer_size,
	short const * options,
	long options_count)
{
	long count = 0;
	char * buffer_cursor = buffer;
	char * buffer_end = buffer + buffer_size;
	D3DXMACRO * macros = static_cast<D3DXMACRO *>(macros_ptr);

	for (long category_index = 0; category_index < definition->get_category_count(); category_index++)
	{
		s_render_method_definition_category const * category = definition->get_category(static_cast<short>(category_index));
		short option_index = 0;

		if (category_index < options_count)
		{
			option_index = options[category_index];
			if (option_index < 0 && !definition->use_automatic_macros())
			{
				option_index = 0;
			}
			else if (option_index > category->options.count - 1)
			{
				option_index = static_cast<short>(category->options.count - 1);
			}
		}

		if (category_index < options_count && option_index >= 0)
		{
			s_render_method_definition_category_option const * option = category->get_option(option_index);

			if (category->vertex_function_name != _string_id_empty_string)
			{
				if (option->vertex_function_name != _string_id_empty_string)
				{
					assert_tag_debug_untracked_jul_11_2011(55, count<macro_count);
					macros[count].Name = string_id_get_string_const(category->vertex_function_name);
					macros[count].Definition = string_id_get_string_const(option->vertex_function_name);
					count++;
				}
				else
				{
					generate_event(
						_event_warning,
						"WARNING: category '%s' option '%s' doesn't have a vertex function name",
						string_id_get_string_const(category->category_name),
						string_id_get_string_const(option->option_name));
				}
			}

			if (category->pixel_function_name != _string_id_empty_string)
			{
				if (option->pixel_function_name != _string_id_empty_string)
				{
					assert_tag_debug_untracked_jul_11_2011(70, count<macro_count);
					macros[count].Name = string_id_get_string_const(category->pixel_function_name);
					macros[count].Definition = string_id_get_string_const(option->pixel_function_name);
					count++;
				}
				else
				{
					generate_event(
						_event_warning,
						"WARNING: category '%s' option '%s' doesn't have a pixel function name",
						string_id_get_string_const(category->category_name),
						string_id_get_string_const(option->option_name));
				}
			}

			if (definition->use_automatic_macros())
			{
				_snprintf(
					buffer_cursor,
					buffer_end - buffer_cursor,
					"category_%s",
					string_id_get_string_const(category->category_name));
				macros[count].Name = buffer_cursor;
				buffer_cursor += strlen(buffer_cursor) + 1;

				_snprintf(
					buffer_cursor,
					buffer_end - buffer_cursor,
					"category_%s_option_%s",
					string_id_get_string_const(category->category_name),
					string_id_get_string_const(option->option_name));
				macros[count].Definition = buffer_cursor;
				count++;
				buffer_cursor += strlen(buffer_cursor) + 1;
			}
		}

		if (definition->use_automatic_macros())
		{
			for (short option_i = 0; option_i < category->options.count; option_i++)
			{
				s_render_method_definition_category_option const * option = category->get_option(option_i);

				_snprintf(
					buffer_cursor,
					buffer_end - buffer_cursor,
					"category_%s_option_%s",
					string_id_get_string_const(category->category_name),
					string_id_get_string_const(option->option_name));
				macros[count].Name = buffer_cursor;
				buffer_cursor += strlen(buffer_cursor) + 1;

				_snprintf(
					buffer_cursor,
					buffer_end - buffer_cursor,
					"%d",
					option_i);
				macros[count].Definition = buffer_cursor;
				count++;
				buffer_cursor += strlen(buffer_cursor) + 1;
			}
		}
	}

	vassert_tag_debug_untracked_jul_11_2011(129, count<macro_count, "Overran temporary dx_macro buffer!");
	vassert_tag_debug_untracked_jul_11_2011(130, buffer_cursor<buffer_end, "Overran temporary dx_macro buffer!");

	return count;
}

void c_macro_builder::append_other_macros(
	void * macros_ptr,
	long entry_point,
	long platform,
	long vertex_type,
	bool vertex_shader,
	bool disable_register_reorder,
	bool use_bool_constants_for_gamma2,
	long * macro_count)
{
	assert_tag_debug_untracked_jul_11_2011(145, IN_RANGE_INCLUSIVE(vertex_type, 0, k_number_of_vertex_types-1));

	D3DXMACRO * macros = static_cast<D3DXMACRO *>(macros_ptr);
	long count = *macro_count;

	macros[count].Name = "entry_point";
	macros[count].Definition = k_entry_point_macro_names[entry_point];
	count++;

	macros[count].Name = "vertex_type";
	macros[count].Definition = k_vertex_type_macro_names[vertex_type];
	count++;

	macros[count].Name = "deform";
	macros[count].Definition = k_deform_macro_names[vertex_type];
	count++;

	macros[count].Name = "SHADER_30";
	macros[count].Definition = "1";
	count++;

	if (vertex_shader)
	{
		macros[count].Name = "VERTEX_SHADER";
		macros[count].Definition = "1";
		count++;
	}
	else
	{
		macros[count].Name = "PIXEL_SHADER";
		macros[count].Definition = "1";
		count++;
	}

	bool use_standard_vs = true;
	if (platform != 1)
	{
		if (vertex_type == 22 || vertex_type == 23 || vertex_type == 24)
		{
			macros[count].Name = "_xenon_tessellation_pre_pass_vs";
			macros[count].Definition = "1";
			count++;
			use_standard_vs = false;
		}
		else if (vertex_type == 25)
		{
			macros[count].Name = "_xenon_tessellation_post_pass_vs";
			macros[count].Definition = "1";
			count++;
			use_standard_vs = false;
		}
	}

	if (use_standard_vs)
	{
		macros[count].Name = "_standard_vs";
		macros[count].Definition = "1";
		count++;
	}

	if (platform == 1)
	{
		macros[count].Name = "pc";
		macros[count].Definition = "1";
		count++;
	}

	if (platform == 0)
	{
		macros[count].Name = "xenon";
		macros[count].Definition = "1";
		count++;
	}

	if (platform == 1 && disable_register_reorder)
	{
		macros[count].Name = "disable_register_reorder";
		macros[count].Definition = "1";
		count++;
	}

	if (use_bool_constants_for_gamma2)
	{
		macros[count].Name = "USE_BOOL_CONSTANTS_FOR_GAMMA2";
		macros[count].Definition = "1";
		count++;
	}

	macros[count].Name = NULL;
	macros[count].Definition = NULL;
	count++;

	*macro_count = count;
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
