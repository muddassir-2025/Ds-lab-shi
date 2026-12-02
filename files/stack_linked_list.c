#include <stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node*next;
} Node;

//keep it global so pop can access it - it is pointer not node
//create node requires malloc
Node* top = NULL;

Node* createNode(int val){
    Node* newNode=malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory Allocation failed");
        return NULL; //if memory allocation fails to prevent segmentation fault
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}

Node* push(Node* top,int val){
    Node* newNode=createNode(val);
    if(top==NULL) return newNode;
    else{
        newNode->next=top;
        top=newNode;
    }
    return top;
}

Node* pop(){
    Node* del = top;
    top=top->next;
    free(del);
    return top;
}

void display(Node* top) {
    while(top != NULL) {
        printf("%d -> ", top->data);
        top = top->next;
    }
    printf("NULL\n");
}

int main(){
    top = push(top,10);
    top = push(top,20);
    display(top);
    pop();
    display(top);
}
