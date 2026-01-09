#include "graph.h"
#include "queue.h"
#include <string.h>

OptimizationMode current_mode = MODE_DISTANCE_WEAR_TEAR;

// --- Graph management functions ---
Edge* create_edge(int dest, int d_cost, int t_cost){
    Edge* e = (Edge*)malloc(sizeof(Edge));
    if(!e){ perror("Edge allocation"); exit(EXIT_FAILURE);}
    e->destination_node_id = dest;
    e->distance_cost = d_cost;
    e->time_cost = t_cost;
    e->next = NULL;
    return e;
}

void initialize_graph(Graph* graph, int num_nodes){
    graph->num_nodes = num_nodes;
    for(int i=0;i<num_nodes;i++){
        graph->nodes[i].id=i;
        graph->nodes[i].adjacency_list_head=NULL;
    }
}

void add_edge(Graph* graph,int start,int end,int d,int t){
    Edge* e=create_edge(end,d,t);
    e->next=graph->nodes[start].adjacency_list_head;
    graph->nodes[start].adjacency_list_head=e;
}

void print_graph(const Graph* graph){
    printf("\n--- Farm Map ---\n");
    for(int i=0;i<graph->num_nodes;i++){
        printf("Field %d:",i);
        Edge* cur=graph->nodes[i].adjacency_list_head;
        while(cur){
            printf(" -> (to %d, Dist:%d, Time:%d)",cur->destination_node_id,cur->distance_cost,cur->time_cost);
            cur=cur->next;
        }
        printf("\n");
    }
}

void free_graph(Graph* graph){
    for(int i=0;i<graph->num_nodes;i++){
        Edge* cur=graph->nodes[i].adjacency_list_head;
        while(cur){
            Edge* tmp=cur;
            cur=cur->next;
            free(tmp);
        }
        graph->nodes[i].adjacency_list_head=NULL;
    }
    graph->num_nodes=0;
}

// --- Optimization mode ---
void set_optimization_mode(OptimizationMode mode){
    current_mode=mode;
    printf("Optimization mode set to %s\n",mode==MODE_DISTANCE_WEAR_TEAR?"Distance/Wear":"Time/Speed");
}

int get_active_weight(const Edge* e){
    return current_mode==MODE_DISTANCE_WEAR_TEAR?e->distance_cost:e->time_cost;
}

// --- Dijkstra for shortest path ---
typedef struct PathData{
    int distance;
    int prev;
} PathData;

void find_min_cost_route(const Graph* graph,int start,int end){
    PathData pd[MAX_NODES];
    bool visited[MAX_NODES]={false};

    for(int i=0;i<graph->num_nodes;i++){
        pd[i].distance=INFINITY;
        pd[i].prev=-1;
    }
    pd[start].distance=0;

    for(int i=0;i<graph->num_nodes;i++){
        int minDist=INFINITY,node=-1;
        for(int j=0;j<graph->num_nodes;j++){
            if(!visited[j] && pd[j].distance<minDist){
                minDist=pd[j].distance;
                node=j;
            }
        }
        if(node==-1) break;
        visited[node]=true;

        Edge* cur=graph->nodes[node].adjacency_list_head;
        while(cur){
            int w=get_active_weight(cur);
            if(pd[node].distance!=INFINITY && pd[node].distance+w<pd[cur->destination_node_id].distance){
                pd[cur->destination_node_id].distance=pd[node].distance+w;
                pd[cur->destination_node_id].prev=node;
            }
            cur=cur->next;
        }
    }

    if(pd[end].distance==INFINITY){
        printf("No path from %d to %d\n",start,end);
    }else{
        printf("Minimum cost from %d to %d: %d\n",start,end,pd[end].distance);
        int path[MAX_NODES],idx=0;
        for(int cur=end;cur!=-1;cur=pd[cur].prev)
            path[idx++]=cur;
        printf("Path: ");
        for(int i=idx-1;i>=0;i--){
            printf("%d",path[i]);
            if(i>0) printf(" -> ");
        }
        printf("\n");
    }
}

// --- MST (Kruskal) ---
void make_set(DisjointSet* ds,int id){ ds->parent[id]=id; ds->rank[id]=0;}
int find_set(DisjointSet* ds,int id){ return ds->parent[id]==id?id:(ds->parent[id]=find_set(ds,ds->parent[id]));}
void union_sets(DisjointSet* ds,int a,int b){
    int ra=find_set(ds,a),rb=find_set(ds,b);
    if(ra!=rb){
        if(ds->rank[ra]<ds->rank[rb]) ds->parent[ra]=rb;
        else if(ds->rank[ra]>ds->rank[rb]) ds->parent[rb]=ra;
        else { ds->parent[rb]=ra; ds->rank[ra]++; }
    }
}

int cmp_edge(const void* a,const void* b){ return ((GlobalEdge*)a)->weight-((GlobalEdge*)b)->weight;}

void calculate_minimum_connection_network(const Graph* graph){
    GlobalEdge edges[MAX_NODES*MAX_NODES];
    int ec=0;
    for(int i=0;i<graph->num_nodes;i++){
        Edge* cur=graph->nodes[i].adjacency_list_head;
        while(cur){
            if(i<cur->destination_node_id){
                edges[ec].source=i;
                edges[ec].destination=cur->destination_node_id;
                edges[ec].weight=cur->distance_cost;
                ec++;
            }
            cur=cur->next;
        }
    }
    qsort(edges,ec,sizeof(GlobalEdge),cmp_edge);
    DisjointSet ds;
    for(int i=0;i<graph->num_nodes;i++) make_set(&ds,i);

    int cost=0,e_used=0;
    printf("MST edges:\n");
    for(int i=0;i<ec;i++){
        int a=edges[i].source,b=edges[i].destination;
        if(find_set(&ds,a)!=find_set(&ds,b)){
            union_sets(&ds,a,b);
            cost+=edges[i].weight;
            e_used++;
            printf("%d <-> %d (%d)\n",a,b,edges[i].weight);
            if(e_used==graph->num_nodes-1) break;
        }
    }
    printf("Total MST cost: %d\n",cost);
}

// --- BFS reachability ---
void operational_reachability_check(const Graph* graph,int start){
    bool visited[MAX_NODES]={false};
    Queue q;
    initialize_queue(&q);
    enqueue(&q,start);
    visited[start]=true;
    int count=1;

    while(!is_empty(&q)){
        int cur=dequeue(&q);
        Edge* e=graph->nodes[cur].adjacency_list_head;
        while(e){
            if(!visited[e->destination_node_id]){
                enqueue(&q,e->destination_node_id);
                visited[e->destination_node_id]=true;
                count++;
            }
            e=e->next;
        }
    }
    printf("Reachable fields from %d: %d/%d\n",start,count,graph->num_nodes);
}

// --- File operations ---
int save_map_to_file(const Graph* g,const char* f){
    FILE* file=fopen(f,"w");
    if(!file) return -1;
    fprintf(file,"%d\n",g->num_nodes);
    for(int i=0;i<g->num_nodes;i++){
        Edge* cur=g->nodes[i].adjacency_list_head;
        while(cur){
            fprintf(file,"%d %d %d %d\n",i,cur->destination_node_id,cur->distance_cost,cur->time_cost);
            cur=cur->next;
        }
    }
    fclose(file);
    return 0;
}

int load_map_from_file(Graph* g,const char* f){
    FILE* file=fopen(f,"r");
    if(!file) return -1;
    int n; fscanf(file,"%d",&n);
    initialize_graph(g,n);
    int s,d,dc,tc;
    while(fscanf(file,"%d %d %d %d",&s,&d,&dc,&tc)==4){
        add_edge(g,s,d,dc,tc);
    }
    fclose(file);
    return 0;
}
