#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\events\\event_context.cpp"

/* ---------- headers */

#include "foundation\baselib\errors\events\event_context.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_event_thread_context::push(char const * type, char const * description, bool display_to_console)
{
	assert_tag_debug_untracked_jul_11_2011(21, type);
	assert_tag_debug_untracked_jul_11_2011(22, description);

	if (VALID_INDEX(m_stack_depth, m_stack.get_count()))
	{
		s_stack_entry & entry = m_stack[m_stack_depth];
		entry.type = type;
		entry.description = description;
		entry.display_to_console = display_to_console;
	}
	else
	{
		halt_tag_debug_untracked_jul_11_2011(38, "exceeded the maximum event context depth!");
	}
	m_stack_depth++;
}

void c_event_thread_context::pop(void)
{
	assert_tag_debug_untracked_jul_11_2011(47, m_stack_depth>0);
	m_stack_depth--;
}

bool c_event_thread_context::describe(e_event_context_query_destination_type type, s_static_string<256> * out_description) const
{
	long current_depth = int_pin(m_stack_depth, 0, m_stack.get_count());
	bool success = false;

	assert_tag_debug_untracked_jul_11_2011(58, out_description);
	out_description->clear();

	switch (type)
	{
	case _event_context_query_destination_console:
		{
			for (long stack_index = 0; stack_index < current_depth; stack_index++)
			{
				s_stack_entry const & entry = m_stack[stack_index];
				if (entry.display_to_console)
				{
					out_description->append(entry.description);
					if (stack_index < current_depth - 1)
					{
						out_description->append(":");
					}
					success = true;
				}
			}
		}
		break;
	case _event_context_query_destination_log:
	case _event_context_query_destination_remote_log:
	case _event_context_query_destination_unknown3:
		{
			for (long stack_index = current_depth - 1; stack_index >= 0; stack_index--)
			{
				s_stack_entry const & entry = m_stack[stack_index];
				out_description->append_print(
					"%s(%s)%s%s",
					stack_index == current_depth - 1 ? "[" : "",
					entry.type,
					entry.description,
					stack_index > 0 ? ":" : "]");
				success = true;
			}
		}
		break;
	default:
		halt_tag_debug_untracked_jul_11_2011(94, "unreachable");
		break;
	}

	return success;
}

/* ---------- private code */
