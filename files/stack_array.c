#include <stdio.h>
#define MAX 5

int stack[MAX];
int top=-1;

void push(int x){
    if(top==MAX-1) printf("stack overflow");
    //pre-increment since idx initiallized to -1... 
    else{
       stack[++top]=x;
       printf("%d\n",x);
    }
}

void pop(){
   if(top==-1) printf("stack underflow"); //no elem inserted-cant pop
    else{
       printf("%d\n",stack[top]);
       top--;
    } 
}

void display(){
    for(int i=top;i>=0;i--) printf("%d",stack[i]);
}

int main(){
    push(10);
    push(20);
    push(30);
    printf("Popped Elements: \n");
    pop();
}


