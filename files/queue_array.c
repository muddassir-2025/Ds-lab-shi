#include<stdio.h>
#define MAX 5

int queue[MAX];
int front=0,rear=-1;

//enqueue
void push(int x){
    if(rear==MAX-1) printf("queue overflow");
    else{
        printf("%d\n",x);
        queue[++rear]=x;
    }
}
void pop(){
    if(front>rear) printf("queue underflow");
    else{
        printf("%d\n",queue[front]);
        front++;
    }
}
void display(){
    for(int i=front;i<=rear;i++) printf("%d",queue[i]);
}

int main(){
    push(10);
    push(20);
    push(30);
    printf("Popped Elements: \n");
    pop();
}