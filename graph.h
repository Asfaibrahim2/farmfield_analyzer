#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_NODES 50
#define INFINITY INT_MAX
#define MAP_FILENAME "farm_map.txt"

// Optimization modes
typedef enum {
    MODE_DISTANCE_WEAR_TEAR, // Optimize for distance/wear
    MODE_TIME_SPEED          // Optimize for time/speed
} OptimizationMode;

extern OptimizationMode current_mode;

// Edge structure
typedef struct Edge {
    int destination_node_id;
    int distance_cost;
    int time_cost;
    struct Edge* next;
} Edge;

// Node structure
typedef struct Node {
    int id;
    Edge* adjacency_list_head;
} Node;

// Graph structure
typedef struct Graph {
    int num_nodes;
    Node nodes[MAX_NODES];
} Graph;

// Global edge structure for MST
typedef struct GlobalEdge {
    int source;
    int destination;
    int weight;
} GlobalEdge;

// Disjoint set structure for MST
typedef struct DisjointSet {
    int parent[MAX_NODES];
    int rank[MAX_NODES];
} DisjointSet;

// Function prototypes
void initialize_graph(Graph* graph, int num_nodes);
void add_edge(Graph* graph, int start, int end, int distance_cost, int time_cost);
void print_graph(const Graph* graph);
void free_graph(Graph* graph);

void set_optimization_mode(OptimizationMode mode);
int get_active_weight(const Edge* edge);

void find_min_cost_route(const Graph* graph, int start_node_id, int end_node_id);
void calculate_minimum_connection_network(const Graph* graph);
void operational_reachability_check(const Graph* graph, int start_node_id);

int save_map_to_file(const Graph* graph, const char* filename);
int load_map_from_file(Graph* graph, const char* filename);

#endif
