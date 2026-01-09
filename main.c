#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Interactive Map Setup ---
void setup_map_interactively(Graph* farm_map) {
    int num_fields = 0;
    int start, end, d_cost, t_cost;
    char buffer[100];

    printf("\n--- Interactive Map Setup ---\n");
    printf("Enter number of fields: ");
    fgets(buffer, sizeof(buffer), stdin);
    sscanf(buffer, "%d", &num_fields);
    if (num_fields <= 0 || num_fields > MAX_NODES) {
        printf("Invalid number of fields. Exiting.\n");
        exit(1);
    }

    initialize_graph(farm_map, num_fields);

    printf("\nEnter roads (start end distance time). Type -1 to finish:\n");
    while (1) {
        printf("Road > ");
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%d", &start) != 1 || start == -1) break;
        if (sscanf(buffer, "%d %d %d %d", &start, &end, &d_cost, &t_cost) == 4) {
            add_edge(farm_map, start, end, d_cost, t_cost);
            add_edge(farm_map, end, start, d_cost, t_cost);
            printf("Added road %d <-> %d\n", start, end);
        } else {
            printf("Invalid input. Try again.\n");
        }
    }

    save_map_to_file(farm_map, MAP_FILENAME);
}

// --- Update Map Function ---
void update_map(Graph* farm_map) {
    int choice, start, end, d_cost, t_cost;
    char buffer[100];

    while (1) {
        printf("\n--- Update Map ---\n");
        printf("1. Add road\n2. Remove road\n3. Update road cost\n4. Back\n");
        printf("Choice > ");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter start end distance time > ");
                fgets(buffer, sizeof(buffer), stdin);
                if (sscanf(buffer, "%d %d %d %d", &start, &end, &d_cost, &t_cost) == 4) {
                    add_edge(farm_map, start, end, d_cost, t_cost);
                    add_edge(farm_map, end, start, d_cost, t_cost);
                    printf("Road added.\n");
                }
                break;
            case 2:
                printf("Enter start end > ");
                fgets(buffer, sizeof(buffer), stdin);
                if (sscanf(buffer, "%d %d", &start, &end) == 2) {
                    Edge **ptr = &farm_map->nodes[start].adjacency_list_head;
                    while (*ptr) {
                        if ((*ptr)->destination_node_id == end) {
                            Edge* temp = *ptr;
                            *ptr = (*ptr)->next;
                            free(temp);
                            break;
                        }
                        ptr = &(*ptr)->next;
                    }
                    ptr = &farm_map->nodes[end].adjacency_list_head;
                    while (*ptr) {
                        if ((*ptr)->destination_node_id == start) {
                            Edge* temp = *ptr;
                            *ptr = (*ptr)->next;
                            free(temp);
                            break;
                        }
                        ptr = &(*ptr)->next;
                    }
                    printf("Road removed.\n");
                }
                break;
            case 3:
                printf("Enter start end new distance new time > ");
                fgets(buffer, sizeof(buffer), stdin);
                if (sscanf(buffer, "%d %d %d %d", &start, &end, &d_cost, &t_cost) == 4) {
                    Edge* edge = farm_map->nodes[start].adjacency_list_head;
                    while (edge) {
                        if (edge->destination_node_id == end) {
                            edge->distance_cost = d_cost;
                            edge->time_cost = t_cost;
                            break;
                        }
                        edge = edge->next;
                    }
                    edge = farm_map->nodes[end].adjacency_list_head;
                    while (edge) {
                        if (edge->destination_node_id == start) {
                            edge->distance_cost = d_cost;
                            edge->time_cost = t_cost;
                            break;
                        }
                        edge = edge->next;
                    }
                    printf("Road updated.\n");
                }
                break;
            case 4:
                save_map_to_file(farm_map, MAP_FILENAME);
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

// --- Main Menu ---
int main() {
    Graph farm_map = {0};
    int option;

    // Load or setup map
    if (load_map_from_file(&farm_map, MAP_FILENAME) != 0) {
        printf("No saved map. Setup required.\n");
        setup_map_interactively(&farm_map);
    } else {
        printf("Map loaded successfully.\n");
    }

    while (1) {
        printf("\n--- Farm Menu ---\n");
        printf("1. Find best route\n");
        printf("2. Change optimization mode\n");
        printf("3. Minimum connection network\n");
        printf("4. Reachability check\n");
        printf("5. Update map\n");
        printf("6. Exit\n");
        printf("Enter option number = ");
        scanf("%d", &option);
        getchar(); // consume newline

        switch (option) {
            case 1: {
                int start, end;
                printf("Enter start and end fields > ");
                scanf("%d %d", &start, &end);
                getchar();
                find_min_cost_route(&farm_map, start, end);
                break;
            }
            case 2: {
                int mode;
                printf("Enter mode (0 = DIST, 1 = TIME) > ");
                scanf("%d", &mode);
                getchar();
                set_optimization_mode(mode == 1 ? MODE_TIME_SPEED : MODE_DISTANCE_WEAR_TEAR);
                break;
            }
            case 3:
                set_optimization_mode(MODE_DISTANCE_WEAR_TEAR);
                calculate_minimum_connection_network(&farm_map);
                break;
            case 4:
                operational_reachability_check(&farm_map, 0);
                break;
            case 5:
                update_map(&farm_map);
                break;
            case 6:
                save_map_to_file(&farm_map, MAP_FILENAME);
                free_graph(&farm_map);
                printf("Map saved. Exiting...\n");
                exit(0);
            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}