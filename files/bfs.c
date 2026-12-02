#include<stdio.h>
#define MAX 5

int a[MAX][MAX]={
    {0,1,0,1}, // 0 → 1, 3
    {1,0,0,1}, // 1 → 0, 3
    {0,0,0,1}, // 2 → 3
    {1,1,1,0}  // 3 → 0, 1, 2
};

int visited[MAX]={0};

//We are not using reccursion in bfs unlike dfs
void bfs(int v){
    int queue[MAX],front=0,rear=-1;
    visited[v]=1;
    queue[++rear]=v;
    while(front<=rear){
        int u = queue[front];
        printf("%d",u);
        //visit neighbours of u [i.e v]
        for(int i=0;i<MAX;i++){
            if(a[u][i]&&!visited[i]){
                visited[i]=1;
                queue[++rear]=i;
            }
        }
        front++;
    }
}

int main(){
    bfs(0);
}