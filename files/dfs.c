#include <stdio.h>
#define MAX 5

//Adjacency matrix to represent graph : 0 means disconnected, 1 means connected 
//eg graph : we have 4 nodes
int a[MAX][MAX]={
    {0,1,0,1}, // 0 → 1, 3
    {1,0,0,1}, // 1 → 0, 3
    {0,0,0,1}, // 2 → 3
    {1,1,1,0}  // 3 → 0, 1, 2
};
int visited[MAX]={0};

//u is. node and u is its neighbour
void dfs(int v){
    printf("%d",v);
    visited[v]=1;
    for(int u=0;u<MAX;u++){
        if(a[v][u] && !visited[u]) dfs(u);
    }
}

int main(){
    dfs(0); //start at 0 node and give path [covering all neighbours]
    return 0;
}

/*
Graph :
       0
      / \
     1   3
      \ /
       2
*/
