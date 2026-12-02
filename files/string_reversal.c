#include <stdio.h>
#define MAX 20

int stack[MAX];
int top=-1;

void push(int x){
    if(top==MAX-1) printf("stack overflow");
    //pre-increment since idx initiallized to -1... 
    else{
       stack[++top]=x;
       //printf("%c",x);
    }
}

void pop(){
   if(top==-1) printf("stack underflow"); //no elem inserted-cant pop
    else{
       //printf("%c",stack[top]);
       top--;
    } 
}

void display(){
    for(int i=top;i>=0;i--) printf("%c",stack[i]);
}

int main(){
    char str[MAX];
    printf("Enter a string : ");
    fgets(str,MAX,stdin); //take input from keyboard and store it in str

    for(int i=0;str[i]!='\0' && str[i]!='\n';i++){
        push(str[i]);
    }

    printf("Reversed string : ");
    display();

    printf("\n");
    return 0;
}


