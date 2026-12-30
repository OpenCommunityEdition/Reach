#pragma once
#ifndef __DELAUNAY_TRIANGULATION_H__
#define __DELAUNAY_TRIANGULATION_H__

/* ---------- headers */

#include "omaha\math\triangulation.h"
#include "omaha\memory\array.h"

/* ---------- constants */

/* ---------- definitions */

struct s_delaunay_edge
{
    long a;
    long b;
};

struct s_delaunay_triangle
{
    s_delaunay_triangle(void)
    {
        set(-1, -1, -1);
        unlink();
        dag_node_index = -1;
    }

    void set(long v0, long v1, long v2)
    {
        p[0] = v0;
        p[1] = v1;
        p[2] = v2;
    }

    void unlink(void)
    {
        neighbor_indices[0] = -1;
        neighbor_indices[1] = -1;
        neighbor_indices[2] = -1;
    }

    long get_local_index_of_vertex(long vertex_index) const;

    long p[3];
    long neighbor_indices[3];
    long dag_node_index;
};

struct dag_node
{
    dag_node(long p1 = NONE, long p2 = NONE, long p3 = NONE);
    void set(long p1, long p2, long p3);
    bool is_leaf(void) const;

    long p1;
    long p2;
    long p3;
    long index_in_triangulation;
    long children[3];
};

class c_delaunay_triangulation :
    public c_triangulation<256>
{
public:
    c_delaunay_triangulation(void);
    ~c_delaunay_triangulation(void);
    bool get_data(array_template<s_delaunay_triangle> * out_triangles);

private:
    virtual bool internal_calculate(real_point2d const * point_list, long point_count);
    bool point_list_remove_duplicates(void);
    void unlink_triangle(array_template<s_delaunay_triangle> * list, long triangle_index);
    void link_triangles(array_template<s_delaunay_triangle> * list, long triangle_index_a, long triangle_index_b, long optional_local_link_index_a);
    void initialize_dag_node_from_triangle_index(dag_node * node, long triangle_index);
    bool triangulation_legal(array_template<dag_node> * dag);
    bool point_on_triangle_boundary(array_template<dag_node> * dag, long point_index, long node_index, long * out_boundary_link_index) const;
    long find_triangle_by_edge(s_delaunay_edge const * edge, array_template<dag_node> * dag);
    long point_location(real_point2d const * point, array_template<dag_node> * dag);
    bool insert_point(long point_index, array_template<dag_node> * dag);
    void fix_winding(s_delaunay_triangle * triangle);
    void legalize_edge(long triangle_index_a, long triangle_index_b, s_delaunay_edge const & edge, array_template<long> * affected_triangles);
    bool edge_is_legal_simple(long triangle_index_a, long triangle_index_b, s_delaunay_edge const & edge, bool * out_degenerate);
    bool edge_is_legal(long triangle_index_a, long triangle_index_b, s_delaunay_edge const & edge, long inserted_point_index);
    long find_leaf_by_triangle_index(array_template<dag_node> * dag, long triangle_index, long node_index);
    long find_leaf_that_contains_point(array_template<dag_node> * dag, real_point2d const * point, long node_index);

    array_template<real_point2d> m_point_list;
    array_template<s_delaunay_triangle> m_triangle_list;
    array_template<s_delaunay_triangle> m_result;
    long m_point_count;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DELAUNAY_TRIANGULATION_H__

