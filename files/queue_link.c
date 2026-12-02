
#include <stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node*next;
} Node;

//keep it global so pop can access it - it is pointer not node
//create node requires malloc
Node* front = NULL;
Node* rear = NULL;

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
//enqueue
Node* push(Node* rear,int val){
    Node* newNode=createNode(val);

    if(newNode==NULL) return rear;
    //if its first node beign inserted at rear(end) then (store its refrence so we can start popping from there)
    if(rear==NULL){
        front=newNode;
        rear=newNode;
        return rear;
    }
    else{
        rear->next=newNode;
        rear=newNode;
    }
    return rear;
}

//dequeue
void pop(){
    Node* del = front;
    if(front==NULL){
        printf("Queue is empty");
        return NULL;
    }
    front=front->next;
    //it means only one node exsist
    if(front==NULL){
        //Queue becomes empty; reset rear to NULL to avoid a dangling pointer(node pointing to freed memory).
        rear=NULL;
    }
    free(del);
}

void display(Node* temp) {
    while(temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main(){
    rear = push(rear,10);
    rear = push(rear,20);
    display(front);
    pop();
    display(front);
}
