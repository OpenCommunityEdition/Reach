#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\math\\delaunay_triangulation.cpp"

/* ---------- headers */

#include "omaha\math\delaunay_triangulation.h"
#include "omaha\math\polygon_math.h"
#include "omaha\math\real_math.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool point_in_triangle2d(real_point2d const * point, real_point2d const * p0, real_point2d const * p1, real_point2d const * p2, real epsilon, real * out_u, real * out_v);
extern real circle_from_points2d(real_point2d const * p0, real_point2d const * p1, real_point2d const * p2, real_point2d * center);

/* ---------- globals */

/* ---------- public code */

bool c_delaunay_triangulation::get_data(array_template<s_delaunay_triangle> * out_triangles)
{
    assert_tag_debug_untracked_jul_11_2011(15, m_result.count>0);
    assert_tag_debug_untracked_jul_11_2011(16, m_point_count>0);
    out_triangles->copy_from(&m_result);
    return true;
}

long s_delaunay_triangle::get_local_index_of_vertex(long vertex_index) const
{
    for (long i = 0; i < 3; i++)
    {
        if (p[i] == vertex_index)
        {
            return i;
        }
    }
    return NONE;
}

dag_node::dag_node(long p1, long p2, long p3)
{
    set(p1, p2, p3);
    index_in_triangulation = NONE;
    for (unsigned long i = 0; i < 3; i++)
    {
        children[i] = NONE;
    }
}

void dag_node::set(long p1, long p2, long p3)
{
    this->p1 = p1;
    this->p2 = p2;
    this->p3 = p3;
}

bool dag_node::is_leaf(void) const
{
    bool leaf = true;
    for (unsigned long i = 0; i < 3; i++)
    {
        if (children[i] != NONE)
        {
            leaf = false;
            break;
        }
    }
    return leaf;
}

/* ---------- private code */

bool c_delaunay_triangulation::internal_calculate(real_point2d const * point_list, long point_count)
{
    bool result = false;

    vassert_tag_debug_untracked_jul_11_2011(29, point_list, "point_list");
    vassert_tag_debug_untracked_jul_11_2011(30, point_count>2, "point_count>2");

    m_point_list.resize(point_count + 3);
    m_point_count = point_count;
    memcpy(m_point_list.get_elements(), point_list, point_count * sizeof(real_point2d));

    if (point_list_remove_duplicates())
    {
        array_template<dag_node> dag;
        dag_node root(m_point_count, m_point_count + 1, m_point_count + 2);
        real max_coord = k_real_min;

        for (long i = 0; i < m_point_count; i++)
        {
            real max_abs = (fabs(m_point_list[i].x) > fabs(m_point_list[i].y))
                ? fabs(m_point_list[i].x)
                : fabs(m_point_list[i].y);
            max_coord = (max_coord > max_abs) ? max_coord : max_abs;
        }

        max_coord *= 3.0f;

        m_point_list[root.p1].x = max_coord;
        m_point_list[root.p1].y = 0.0f;
        m_point_list[root.p2].x = 0.0f;
        m_point_list[root.p2].y = max_coord;
        m_point_list[root.p3].x = -max_coord;
        m_point_list[root.p3].y = -max_coord;

        m_triangle_list.clear();

        s_delaunay_triangle root_triangle;
        root_triangle.set(root.p1, root.p2, root.p3);
        fix_winding(&root_triangle);
        root_triangle.dag_node_index = 0;

        root.index_in_triangulation = m_triangle_list.append(root_triangle);
        dag.append(root);

        for (long i = 0; i < m_point_count; i++)
        {
            result = insert_point(i, &dag);
            if (result)
            {
                assert_tag_debug_untracked_jul_11_2011(76, triangulation_legal(&dag));
            }
            else
            {
                break;
            }
        }

        if (result)
        {
            array_template<long> triangle_index_remap;
            triangle_index_remap.resize_fill(m_triangle_list.count, NONE);

            for (long i = 0; i < m_triangle_list.count; i++)
            {
                s_delaunay_triangle tri = m_triangle_list[i];
                long node_ref = tri.dag_node_index;
                dag_node * node = dag.get_element(node_ref);

                if (node->index_in_triangulation != NONE)
                {
                    bool uses_super_vertex = false;

                    for (long j = 0; j < 3; j++)
                    {
                        if (tri.p[j] >= m_point_count)
                        {
                            uses_super_vertex = true;
                            break;
                        }
                    }

                    if (!uses_super_vertex)
                    {
                        tri.unlink();
                        triangle_index_remap[i] = m_result.append(tri);
                    }
                }
            }

            if (m_result.count > 0)
            {
                for (long i = 0; i < m_result.count; i++)
                {
                    s_delaunay_triangle & tri = m_result[i];

                    for (long link_index = 0; link_index < 3; link_index++)
                    {
                        if (tri.neighbor_indices[link_index] != NONE)
                        {
                            assert_tag_debug_untracked_jul_11_2011(124, triangle_index_remap[tri.neighbor_indices[link_index]]!=NONE);
                            tri.neighbor_indices[link_index] = triangle_index_remap[tri.neighbor_indices[link_index]];
                        }
                    }
                }

                for (long i = 0; i < m_result.count - 1; i++)
                {
                    for (long j = i + 1; j < m_result.count; j++)
                    {
                        link_triangles(&m_result, i, j, NONE);
                    }
                }
            }
            else
            {
                result = false;
            }
        }
    }

    return result;
}

bool c_delaunay_triangulation::point_list_remove_duplicates(void)
{
    assert_tag_debug_untracked_jul_11_2011(152, m_point_list.size()>0);
    assert_tag_debug_untracked_jul_11_2011(153, m_point_count>0);

    long duplicate_index;

    do
    {
        duplicate_index = NONE;

        for (long i = 0; i < m_point_count; i++)
        {
            real_point2d * p0 = &m_point_list[i];

            for (long j = 0; j < m_point_count; j++)
            {
                if (i != j)
                {
                    real_point2d * p1 = &m_point_list[j];

                    if (distance2d(p0, p1) < k_valid_real_epsilon)
                    {
                        duplicate_index = j;
                        break;
                    }
                }
            }

            if (duplicate_index != NONE)
            {
                break;
            }
        }

        if (duplicate_index != NONE)
        {
            m_point_list.delete_element(duplicate_index);
            m_point_count--;
        }
    }
    while (duplicate_index != NONE);

    return m_point_count > 2;
}

void c_delaunay_triangulation::unlink_triangle(array_template<s_delaunay_triangle> * list, long triangle_index)
{
    assert_tag_debug_untracked_jul_11_2011(197, VALID_INDEX(triangle_index, list->size()));

    s_delaunay_triangle * tri = &(*list)[triangle_index];

    for (long i = 0; i < 3; i++)
    {
        if (tri->neighbor_indices[i] != NONE)
        {
            s_delaunay_triangle * neighbor = &(*list)[tri->neighbor_indices[i]];

            for (long j = 0; j < 3; j++)
            {
                if (neighbor->neighbor_indices[j] == triangle_index)
                {
                    neighbor->neighbor_indices[j] = NONE;
                }
            }
        }
    }

    tri->unlink();
}

void c_delaunay_triangulation::link_triangles(array_template<s_delaunay_triangle> * list, long triangle_index_a, long triangle_index_b, long optional_local_link_index_a)
{
    assert_tag_debug_untracked_jul_11_2011(226, VALID_INDEX(triangle_index_a, list->size()));
    assert_tag_debug_untracked_jul_11_2011(227, VALID_INDEX(triangle_index_b, list->size()) || optional_local_link_index_a!=NONE);

    if (optional_local_link_index_a != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(230, VALID_INDEX(optional_local_link_index_a,3));
    }

    s_delaunay_triangle * first_tri = &(*list)[triangle_index_a];

    if (triangle_index_b == NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(237, optional_local_link_index_a!=NONE);
        if (VALID_INDEX(optional_local_link_index_a, 3))
        {
            first_tri->neighbor_indices[optional_local_link_index_a] = NONE;
        }
        return;
    }

    long i;
    long idx_b;
    s_delaunay_triangle * second_tri = &(*list)[triangle_index_b];
    long shared_link_a = NONE;
    long local_link_b = NONE;
    for (i = (optional_local_link_index_a == NONE) ? 0 : optional_local_link_index_a; i < 3; i++)
    {
        for (idx_b = 0; idx_b < 3; idx_b++)
        {
            if (first_tri->p[i] == second_tri->p[idx_b])
            {
                long prev_j = idx_b - 1;
                long prev_i = i - 1;

                if (prev_j < 0)
                {
                    prev_j = 2;
                }
                if (prev_i < 0)
                {
                    prev_i = 2;
                }

                if (first_tri->p[(i + 1) % 3] == second_tri->p[prev_j])
                {
                    shared_link_a = i;
                    local_link_b = prev_j;
                    break;
                }
                else if (first_tri->p[prev_i] == second_tri->p[(idx_b + 1) % 3])
                {
                    shared_link_a = prev_i;
                    local_link_b = idx_b;
                    break;
                }
            }
        }
    }

    if (shared_link_a != NONE && local_link_b != NONE)
    {
        first_tri->neighbor_indices[shared_link_a] = triangle_index_b;
        second_tri->neighbor_indices[local_link_b] = triangle_index_a;
    }
}

void c_delaunay_triangulation::initialize_dag_node_from_triangle_index(dag_node * node, long triangle_index)
{
    assert_tag_debug_untracked_jul_11_2011(295, VALID_INDEX(triangle_index, m_triangle_list.count));

    s_delaunay_triangle * tri = &m_triangle_list[triangle_index];
    node->set(tri->p[0], tri->p[1], tri->p[2]);
    fix_winding(tri);
    node->index_in_triangulation = triangle_index;
}

bool c_delaunay_triangulation::triangulation_legal(array_template<dag_node> * dag)
{
    bool is_legal = true;

    for (long i = 0; i < m_triangle_list.count; i++)
    {
        s_delaunay_triangle triangle = m_triangle_list[i];
        dag_node * dag_node_ptr;
        long dag_index = triangle.dag_node_index;
        dag_node_ptr = dag->get_element(dag_index);

        if (dag_node_ptr->index_in_triangulation != NONE)
        {
            for (long j = 0; j < 3; j++)
            {
                if (triangle.neighbor_indices[j] == NONE)
                {
                    is_legal = !(triangle.p[j] < m_point_count && triangle.p[(j + 1) % 3] < m_point_count);
                    if (!is_legal)
                    {
                        break;
                    }
                }
            }
        }
    }

    return is_legal;
}

bool c_delaunay_triangulation::point_on_triangle_boundary(array_template<dag_node> * dag, long point_index, long node_index, long * out_boundary_link_index) const
{
    vector2d edge_vec;
    real_point2d const * point;
    dag_node * node;
    bool on_boundary = false;

    node = dag->get_element(node_index);
    point = &m_point_list[point_index];

    *out_boundary_link_index = NONE;

    vector_from_points2d(&m_point_list[node->p1], &m_point_list[node->p2], &edge_vec);
    if (point_to_line_distance2d(point, &m_point_list[node->p1], &edge_vec) < k_valid_real_epsilon)
    {
        on_boundary = true;
        *out_boundary_link_index = 0;
    }
    else
    {
        vector_from_points2d(&m_point_list[node->p2], &m_point_list[node->p3], &edge_vec);
        if (point_to_line_distance2d(point, &m_point_list[node->p2], &edge_vec) < k_valid_real_epsilon)
        {
            on_boundary = true;
            *out_boundary_link_index = 1;
        }
        else
        {
            vector_from_points2d(&m_point_list[node->p3], &m_point_list[node->p1], &edge_vec);
            if (point_to_line_distance2d(point, &m_point_list[node->p3], &edge_vec) < k_valid_real_epsilon)
            {
                on_boundary = true;
                *out_boundary_link_index = 2;
            }
        }
    }

    return on_boundary;
}

long c_delaunay_triangulation::find_triangle_by_edge(s_delaunay_edge const * edge, array_template<dag_node> * dag)
{
    long result = NONE;

    assert_tag_debug_untracked_jul_11_2011(377, triangulation_legal(dag));

    for (long i = 0; i < m_triangle_list.count; i++)
    {
        s_delaunay_triangle * tri = &m_triangle_list[i];

        if (tri->dag_node_index != NONE)
        {
            dag_node * node = dag->get_element(tri->dag_node_index);

            if (node->is_leaf()
                && tri->get_local_index_of_vertex(edge->a) != NONE
                && tri->get_local_index_of_vertex(edge->b) != NONE)
            {
                result = i;
                break;
            }
        }
    }

    return result;
}

long c_delaunay_triangulation::point_location(real_point2d const * point, array_template<dag_node> * dag)
{
    long result = NONE;

    assert_tag_debug_untracked_jul_11_2011(404, triangulation_legal(dag));

    for (long i = 0; i < m_triangle_list.count; i++)
    {
        s_delaunay_triangle * tri = &m_triangle_list[i];

        if (tri->dag_node_index != NONE)
        {
            dag_node * leaf = dag->get_element(tri->dag_node_index);

            if (leaf->is_leaf())
            {
                assert_tag_debug_untracked_jul_11_2011(414, i==leaf->index_in_triangulation);

                real u;
                real v;
                if (point_in_triangle2d(point, &m_point_list[tri->p[0]], &m_point_list[tri->p[1]], &m_point_list[tri->p[2]], &v, &u))
                {
                    result = i;
                    break;
                }
            }
        }
    }

    return result;
}

bool c_delaunay_triangulation::insert_point(long point_index, array_template<dag_node> * dag)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(433, m_point_count>0);
    assert_tag_debug_untracked_jul_11_2011(434, VALID_INDEX(point_index, m_point_count));
    assert_tag_debug_untracked_jul_11_2011(435, dag->size()>0);

    long node_index = find_leaf_that_contains_point(dag, &m_point_list[point_index], 0);

    if (node_index != NONE)
    {
        result = true;

        array_template<long> affected_triangles;
        dag_node child_pair[2];
        array_template<s_delaunay_edge> edges_to_check;
        long boundary_link_index = NONE;

        if (point_on_triangle_boundary(dag, point_index, node_index, &boundary_link_index))
        {
            assert_tag_debug_untracked_jul_11_2011(451, boundary_link_index!=NONE);

            dag_node * node = dag->get_element(node_index);
            s_delaunay_triangle * tri = &m_triangle_list[node->index_in_triangulation];

            child_pair[0].set(tri->p[boundary_link_index], point_index, tri->p[(boundary_link_index + 2) % 3]);
            child_pair[1].set(point_index, tri->p[(boundary_link_index + 1) % 3], tri->p[(boundary_link_index + 2) % 3]);

            for (long i = 0; i < 3; i++)
            {
                if (i != boundary_link_index && tri->neighbor_indices[i] != NONE)
                {
                    affected_triangles.append(tri->neighbor_indices[i]);
                    s_delaunay_edge edge;
                    edge.a = tri->p[i];
                    edge.b = tri->p[(i + 1) % 3];
                    edges_to_check.append(edge);
                }
            }

            for (long i = 0; i < 2; i++)
            {
                long appended_dag = dag->append(child_pair[i]);
                node = dag->get_element(node_index);
                node->children[i] = appended_dag;

                s_delaunay_triangle child_triangle;
                dag_node * child_entry = &child_pair[i];
                child_triangle.set(child_entry->p1, child_entry->p2, child_entry->p3);
                fix_winding(&child_triangle);
                child_triangle.dag_node_index = appended_dag;

                long tri_idx = m_triangle_list.append(child_triangle);
                affected_triangles.append(tri_idx);

                dag_node * appended_node = dag->get_element(appended_dag);
                appended_node->index_in_triangulation = tri_idx;
            }

            tri = &m_triangle_list[node->index_in_triangulation];

            if (tri->neighbor_indices[boundary_link_index] != NONE)
            {
                long adjacent_triangle_index = tri->neighbor_indices[boundary_link_index];
                s_delaunay_triangle * linked_tri = &m_triangle_list[adjacent_triangle_index];
                long opposite_node_index = linked_tri->dag_node_index;
                dag_node * linked_node = dag->get_element(opposite_node_index);
                long local_link_back = NONE;

                for (long i = 0; i < 3; i++)
                {
                    if (linked_tri->neighbor_indices[i] == node->index_in_triangulation)
                    {
                        local_link_back = i;
                        break;
                    }
                }

                assert_tag_debug_untracked_jul_11_2011(512, local_link_back!=NONE);

                for (long i = 0; i < 3; i++)
                {
                    if (i != local_link_back && linked_tri->neighbor_indices[i] != NONE)
                    {
                        affected_triangles.append(linked_tri->neighbor_indices[i]);
                        s_delaunay_edge edge;
                        edge.a = linked_tri->p[i];
                        edge.b = linked_tri->p[(i + 1) % 3];
                        edges_to_check.append(edge);
                    }
                }

                child_pair[0].set(linked_tri->p[local_link_back], point_index, linked_tri->p[(local_link_back + 2) % 3]);
                child_pair[1].set(point_index, linked_tri->p[(local_link_back + 1) % 3], linked_tri->p[(local_link_back + 2) % 3]);

                for (long i = 0; i < 2; i++)
                {
                    long appended_dag = dag->append(child_pair[i]);
                    linked_node = dag->get_element(opposite_node_index);
                    linked_node->children[i] = appended_dag;

                    s_delaunay_triangle child_triangle;
                    dag_node * child_entry = &child_pair[i];
                    child_triangle.set(child_entry->p1, child_entry->p2, child_entry->p3);
                    fix_winding(&child_triangle);
                    child_triangle.dag_node_index = appended_dag;

                    long tri_idx = m_triangle_list.append(child_triangle);
                    affected_triangles.append(tri_idx);

                    dag_node * appended_node = dag->get_element(appended_dag);
                    appended_node->index_in_triangulation = tri_idx;
                }

                m_triangle_list[linked_node->index_in_triangulation].unlink();
                linked_node->index_in_triangulation = NONE;
            }

            node = dag->get_element(node_index);
            m_triangle_list[node->index_in_triangulation].unlink();
            node->index_in_triangulation = NONE;
        }
        else
        {
            dag_node * parent_node = dag->get_element(node_index);
            dag_node split_nodes[3];

            split_nodes[0].set(parent_node->p1, parent_node->p2, point_index);
            split_nodes[1].set(parent_node->p2, parent_node->p3, point_index);
            split_nodes[2].set(parent_node->p3, parent_node->p1, point_index);

            s_delaunay_triangle * tri = m_triangle_list.get_element(parent_node->index_in_triangulation);

            for (long i = 0; i < 3; i++)
            {
                if (tri->neighbor_indices[i] != NONE)
                {
                    affected_triangles.append(tri->neighbor_indices[i]);
                    s_delaunay_edge edge;
                    edge.a = tri->p[i];
                    edge.b = tri->p[(i + 1) % 3];
                    edges_to_check.append(edge);
                }
            }

            for (long i = 0; i < 3; i++)
            {
                long appended_dag = dag->append(split_nodes[i]);
                parent_node = dag->get_element(node_index);
                parent_node->children[i] = appended_dag;

                s_delaunay_triangle child_triangle;
                child_triangle.set(split_nodes[i].p1, split_nodes[i].p2, split_nodes[i].p3);
                fix_winding(&child_triangle);
                child_triangle.dag_node_index = appended_dag;

                long tri_idx = m_triangle_list.append(child_triangle);
                affected_triangles.append(tri_idx);

                dag_node * child_dag_node = dag->get_element(appended_dag);
                child_dag_node->index_in_triangulation = tri_idx;
            }

            parent_node = dag->get_element(node_index);
            m_triangle_list[parent_node->index_in_triangulation].unlink();
            parent_node->index_in_triangulation = NONE;
        }

        for (long i = 0; i < affected_triangles.count - 1; i++)
        {
            for (long j = i + 1; j < affected_triangles.count; j++)
            {
                link_triangles(&m_triangle_list, affected_triangles[i], affected_triangles[j], NONE);
            }
        }

        while (edges_to_check.count > 0 && result)
        {
            s_delaunay_edge edge = edges_to_check[edges_to_check.count - 1];
            edges_to_check.delete_element(edges_to_check.count - 1);

            long triangle_index = find_triangle_by_edge(&edge, dag);
            assert_tag_debug_untracked_jul_11_2011(629, triangle_index!=NONE);

            {
            s_delaunay_triangle cur_tri = m_triangle_list[triangle_index];

            for (long link_index = 0; link_index < 3; link_index++)
            {
                if ((cur_tri.p[link_index] == edge.a && cur_tri.p[(link_index + 1) % 3] == edge.b)
                    || (cur_tri.p[link_index] == edge.b && cur_tri.p[(link_index + 1) % 3] == edge.a))
                {
                    if (cur_tri.neighbor_indices[link_index] != NONE)
                    {
                    bool degenerate = false;

                    if (!edge_is_legal_simple(triangle_index, cur_tri.neighbor_indices[link_index], edge, &degenerate))
                    {
                        legalize_edge(triangle_index, cur_tri.neighbor_indices[link_index], edge, &affected_triangles);
                        assert_tag_debug_untracked_jul_11_2011(647, triangulation_legal(dag));

                        s_delaunay_triangle tri_neighbor = m_triangle_list[cur_tri.neighbor_indices[link_index]];
                        dag_node updated_nodes[2];

                        initialize_dag_node_from_triangle_index(&updated_nodes[0], triangle_index);
                        initialize_dag_node_from_triangle_index(&updated_nodes[1], cur_tri.neighbor_indices[link_index]);

                        long child_indices[2];
                        child_indices[0] = dag->append(updated_nodes[0]);
                        child_indices[1] = dag->append(updated_nodes[1]);

                        dag_node * prior_node_a = dag->get_element(cur_tri.dag_node_index);
                        dag_node * prev_node_b = dag->get_element(tri_neighbor.dag_node_index);

                        prior_node_a->index_in_triangulation = NONE;
                        prev_node_b->index_in_triangulation = NONE;

                        m_triangle_list[triangle_index].dag_node_index = child_indices[0];
                        m_triangle_list[cur_tri.neighbor_indices[link_index]].dag_node_index = child_indices[1];

                        for (long k = 0; k < 2; k++)
                        {
                            prior_node_a->children[k] = child_indices[k];
                            prev_node_b->children[k] = child_indices[k];
                        }

                        long opposite_point_index = NONE;

                        for (long k = 0; k < 3; k++)
                        {
                            s_delaunay_triangle * tri_a = &m_triangle_list[triangle_index];
                            s_delaunay_triangle * tri_b = &m_triangle_list[cur_tri.neighbor_indices[link_index]];

                            if (tri_a->p[k] != point_index && tri_a->p[k] != edge.a && tri_a->p[k] != edge.b)
                            {
                                assert_tag_debug_untracked_jul_11_2011(683, opposite_point_index==NONE);
                                opposite_point_index = tri_a->p[k];
                                break;
                            }
                            if (tri_b->p[k] != point_index && tri_b->p[k] != edge.a && tri_b->p[k] != edge.b)
                            {
                                assert_tag_debug_untracked_jul_11_2011(690, opposite_point_index==NONE);
                                opposite_point_index = tri_b->p[k];
                                break;
                            }
                        }

                        assert_tag_debug_untracked_jul_11_2011(696, opposite_point_index!=NONE);

                        s_delaunay_edge queued_edges[2];
                        queued_edges[0].a = queued_edges[1].a = opposite_point_index;
                        queued_edges[0].b = edge.a;
                        queued_edges[1].b = edge.b;

                        for (long k = 0; k < 2; k++)
                        {
                            bool should_queue = true;
                            s_delaunay_edge * edge_ptr = &queued_edges[k];

                            for (long m = 0; m < edges_to_check.count; m++)
                            {
                                s_delaunay_edge * existing = edges_to_check.get_element(m);

                                if ((existing->a == edge_ptr->a && existing->b == edge_ptr->b)
                                    || (existing->a == edge_ptr->b && existing->b == edge_ptr->a))
                                {
                                    should_queue = false;
                                    break;
                                }
                            }

                            if (should_queue)
                            {
                                edges_to_check.append(queued_edges[k]);
                            }
                        }
                    }
                    if (degenerate)
                    {
                        result = false;
                    }
                    }
                    break;
                }
            }
            }
        }
    }

    return result;
}

void c_delaunay_triangulation::fix_winding(s_delaunay_triangle * triangle)
{
    bool try_again = true;
    vector2d edge_0;
    vector2d edge_1;

    vector_from_points2d(&m_point_list[triangle->p[1]], &m_point_list[triangle->p[0]], &edge_0);
    vector_from_points2d(&m_point_list[triangle->p[2]], &m_point_list[triangle->p[1]], &edge_1);

    real det = cross_product2d(&edge_0, &edge_1);

    if (fabs(det) > k_valid_real_epsilon)
    {
        try_again = false;
        if (det < 0.0f)
        {
            long saved_index = triangle->p[1];
            triangle->p[1] = triangle->p[0];
            triangle->p[0] = saved_index;

            saved_index = triangle->neighbor_indices[2];
            triangle->neighbor_indices[2] = triangle->neighbor_indices[0];
            triangle->neighbor_indices[0] = saved_index;
        }
    }

    if (try_again)
    {
        try_again = true;

        real_point2d scaled_coords[3];
        long i;

        for (i = 0; i < 3; i++)
        {
            scaled_coords[i] = m_point_list[triangle->p[i]];
            scaled_coords[i].x *= 1.0f / k_valid_real_epsilon;
            scaled_coords[i].y *= 1.0f / k_valid_real_epsilon;
        }

        vector2d scaled_vec0;
        vector2d edge1_scaled;

        vector_from_points2d(&scaled_coords[1], &scaled_coords[0], &scaled_vec0);
        vector_from_points2d(&scaled_coords[2], &scaled_coords[1], &edge1_scaled);

        real cross_scaled = cross_product2d(&scaled_vec0, &edge1_scaled);

        if (fabs(cross_scaled) > k_valid_real_epsilon)
        {
            try_again = false;
            if (cross_scaled < 0.0f)
            {
                long temp = triangle->p[1];
                triangle->p[1] = triangle->p[0];
                triangle->p[0] = temp;

                temp = triangle->neighbor_indices[2];
                triangle->neighbor_indices[2] = triangle->neighbor_indices[0];
                triangle->neighbor_indices[0] = temp;
            }
        }

        assert_tag_debug_untracked_jul_11_2011(811, !try_again);
    }
}

void c_delaunay_triangulation::legalize_edge(long triangle_index_a, long triangle_index_b, s_delaunay_edge const & edge, array_template<long> * affected_triangles)
{
    s_delaunay_triangle * tri_a = &m_triangle_list[triangle_index_a];
    s_delaunay_triangle * tri_b = &m_triangle_list[triangle_index_b];
    long local_index_edge_a;
    long local_index_edge_b;
    s_delaunay_edge opposite_edge;

    local_index_edge_a = tri_a->get_local_index_of_vertex(edge.a);
    local_index_edge_b = tri_a->get_local_index_of_vertex(edge.b);
    assert_tag_debug_untracked_jul_11_2011(827, local_index_edge_b!=NONE && local_index_edge_a!=NONE);
    opposite_edge.a = tri_a->p[3 - (local_index_edge_a + local_index_edge_b)];

    local_index_edge_a = tri_b->get_local_index_of_vertex(edge.a);
    local_index_edge_b = tri_b->get_local_index_of_vertex(edge.b);
    assert_tag_debug_untracked_jul_11_2011(833, local_index_edge_b!=NONE && local_index_edge_a!=NONE);
    opposite_edge.b = tri_b->p[3 - (local_index_edge_a + local_index_edge_b)];

    array_template<long> neighbors_to_relink;

    for (long i = 0; i < 3; i++)
    {
        long neighbors[2];
        neighbors[0] = tri_a->neighbor_indices[i];
        neighbors[1] = tri_b->neighbor_indices[i];

        for (long j = 0; j < 2; j++)
        {
            if (neighbors[j] != NONE && neighbors[j] != triangle_index_a && neighbors[j] != triangle_index_b)
            {
                neighbors_to_relink.append(neighbors[j]);
            }
        }
    }

    for (long i = 0; i < neighbors_to_relink.count; i++)
    {
        long neighbor_index = neighbors_to_relink[i];
        bool already_present = false;

        for (long j = 0; j < affected_triangles->count; j++)
        {
            if (*affected_triangles->get_element(j) == neighbor_index)
            {
                already_present = true;
                break;
            }
        }

        if (!already_present)
        {
            affected_triangles->append(neighbor_index);
        }
    }

    unlink_triangle(&m_triangle_list, triangle_index_a);
    unlink_triangle(&m_triangle_list, triangle_index_b);

    tri_a->set(edge.a, opposite_edge.a, opposite_edge.b);
    fix_winding(tri_a);
    tri_b->set(edge.b, opposite_edge.b, opposite_edge.a);
    fix_winding(tri_b);

    neighbors_to_relink.append(triangle_index_a);
    neighbors_to_relink.append(triangle_index_b);

    for (long i = 0; i < neighbors_to_relink.count - 1; i++)
    {
        for (long j = i + 1; j < neighbors_to_relink.count; j++)
        {
            link_triangles(&m_triangle_list, neighbors_to_relink[i], neighbors_to_relink[j], NONE);
        }
    }
}

bool c_delaunay_triangulation::edge_is_legal_simple(long triangle_index_a, long triangle_index_b, s_delaunay_edge const & edge, bool * out_degenerate)
{
    s_delaunay_edge opposite_edge;
    long local_index_edge_a;
    bool legal = true;
    s_delaunay_triangle * tri_a = &m_triangle_list[triangle_index_a];
    s_delaunay_triangle * tri_b = &m_triangle_list[triangle_index_b];
    long local_index_edge_b;
    real circle_radius_b;
    real_point2d center_second;
    real radius_for_tri_a;
    real_point2d left_center;

    local_index_edge_a = tri_a->get_local_index_of_vertex(edge.a);
    local_index_edge_b = tri_a->get_local_index_of_vertex(edge.b);
    assert_tag_debug_untracked_jul_11_2011(908, local_index_edge_b!=NONE && local_index_edge_a!=NONE);
    opposite_edge.a = tri_a->p[3 - (local_index_edge_a + local_index_edge_b)];

    local_index_edge_a = tri_b->get_local_index_of_vertex(edge.a);
    local_index_edge_b = tri_b->get_local_index_of_vertex(edge.b);
    assert_tag_debug_untracked_jul_11_2011(914, local_index_edge_b!=NONE && local_index_edge_a!=NONE);
    opposite_edge.b = tri_b->p[3 - (local_index_edge_a + local_index_edge_b)];

    assert_tag_debug_untracked_jul_11_2011(918, opposite_edge.a!=opposite_edge.b);

    radius_for_tri_a = circle_from_points2d(&m_point_list[edge.a], &m_point_list[opposite_edge.a], &m_point_list[edge.b], &left_center);

    if (radius_for_tri_a <= k_real_epsilon)
    {
        *out_degenerate = true;
    }
    else
    {
        legal = legal && !point_in_circle(&m_point_list[opposite_edge.b], &left_center, radius_for_tri_a);
    }

    if (legal)
    {
        circle_radius_b = circle_from_points2d(&m_point_list[edge.a], &m_point_list[opposite_edge.b], &m_point_list[edge.b], &center_second);

        if (circle_radius_b <= k_real_epsilon)
        {
            *out_degenerate = true;
        }
        else
        {
            legal = legal && !point_in_circle(&m_point_list[opposite_edge.a], &center_second, circle_radius_b);
        }
    }

    return legal;
}

bool c_delaunay_triangulation::edge_is_legal(long triangle_index_a, long triangle_index_b, s_delaunay_edge const & edge, long inserted_point_index)
{
    bool legal = true;

    if (edge.a < m_point_count || edge.b < m_point_count)
    {
        s_delaunay_triangle * tri_a = &m_triangle_list[triangle_index_a];
        s_delaunay_triangle * tri_b = &m_triangle_list[triangle_index_b];
        long local_index_edge_a;
        long local_index_edge_b;
        s_delaunay_edge opposite_edge;

        local_index_edge_a = tri_a->get_local_index_of_vertex(edge.a);
        local_index_edge_b = tri_a->get_local_index_of_vertex(edge.b);
        assert_tag_debug_untracked_jul_11_2011(970, local_index_edge_b!=NONE && local_index_edge_a!=NONE);
        opposite_edge.a = tri_a->p[3 - (local_index_edge_a + local_index_edge_b)];

        local_index_edge_a = tri_b->get_local_index_of_vertex(edge.a);
        local_index_edge_b = tri_b->get_local_index_of_vertex(edge.b);
        assert_tag_debug_untracked_jul_11_2011(976, local_index_edge_b!=NONE && local_index_edge_a!=NONE);
        opposite_edge.b = tri_b->p[3 - (local_index_edge_a + local_index_edge_b)];

        assert_tag_debug_untracked_jul_11_2011(980, opposite_edge.a==inserted_point_index || opposite_edge.b==inserted_point_index);

        if (opposite_edge.a < m_point_count && opposite_edge.b < m_point_count)
        {
            if (edge.a < m_point_count && edge.b < m_point_count)
            {
                real_point2d center;
                real radius = circle_from_points2d(&m_point_list[edge.a], &m_point_list[edge.b], &m_point_list[opposite_edge.a], &center);
                assert_tag_debug_untracked_jul_11_2011(992, radius>k_real_epsilon);
                if (radius > k_real_epsilon)
                {
                    legal = !point_in_circle(&m_point_list[inserted_point_index], &center, radius);
                }
            }
            else
            {
                legal = false;
            }
        }
        else if (opposite_edge.a >= m_point_count && opposite_edge.b >= m_point_count)
        {
            assert_tag_debug_untracked_jul_11_2011(1009, 0);
        }
        else if (opposite_edge.a >= m_point_count || opposite_edge.b >= m_point_count)
        {
            if (edge.a < m_point_count && edge.b < m_point_count)
            {
                legal = true;
            }
            else
            {
                if (((edge.a > edge.b) ? edge.a : edge.b) < ((opposite_edge.a > opposite_edge.b) ? opposite_edge.a : opposite_edge.b))
                {
                    legal = true;
                }
                else
                {
                    legal = false;
                }
            }
        }
    }
    else
    {
        legal = true;
    }

    return legal;
}

long c_delaunay_triangulation::find_leaf_by_triangle_index(array_template<dag_node> * dag, long triangle_index, long node_index)
{
    dag_node * node = dag->get_element(node_index);

    assert_tag_debug_untracked_jul_11_2011(1051, VALID_INDEX(node->p1, m_point_count+3));
    assert_tag_debug_untracked_jul_11_2011(1052, VALID_INDEX(node->p2, m_point_count+3));
    assert_tag_debug_untracked_jul_11_2011(1053, VALID_INDEX(node->p3, m_point_count+3));

    long result = NONE;

    if (node->index_in_triangulation == triangle_index)
    {
        result = node_index;
    }
    else if (!node->is_leaf())
    {
        for (unsigned long i = 0; i < 3; i++)
        {
            if (node->children[i] != NONE)
            {
                long child_result = find_leaf_by_triangle_index(dag, triangle_index, node->children[i]);

                if (child_result != NONE)
                {
                    result = child_result;
                    break;
                }
            }
        }
    }

    return result;
}

long c_delaunay_triangulation::find_leaf_that_contains_point(array_template<dag_node> * dag, real_point2d const * point, long node_index)
{
    dag_node * node = dag->get_element(node_index);

    assert_tag_debug_untracked_jul_11_2011(1086, VALID_INDEX(node->p1, m_point_count+3));
    assert_tag_debug_untracked_jul_11_2011(1087, VALID_INDEX(node->p2, m_point_count+3));
    assert_tag_debug_untracked_jul_11_2011(1088, VALID_INDEX(node->p3, m_point_count+3));

    real v;
    long contained_leaf = NONE;
    real u;

    if (point_in_triangle2d(point, &m_point_list[node->p1], &m_point_list[node->p2], &m_point_list[node->p3], k_valid_real_epsilon, &v, &u))
    {
        if (node->is_leaf())
        {
            contained_leaf = node_index;
        }
        else
        {
            for (unsigned long i = 0; i < 3; i++)
            {
                if (node->children[i] != NONE)
                {
                    long child_result = find_leaf_that_contains_point(dag, point, node->children[i]);

                    if (child_result != NONE)
                    {
                        contained_leaf = child_result;
                        break;
                    }
                }
            }
        }
    }

    return contained_leaf;
}
