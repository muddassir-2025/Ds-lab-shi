# include <stdio.h>
# define MAX 10

int main(){
    //string s= "({[]})" - since C dosent have strings we use char arr
    char arr[MAX]={'(','{','[',']','}',')','\0'};
    int stack[MAX],top=-1;
    //still we dont reach end push
    for(int i=0;arr[i]!='\0';i++){
        //open
        if(arr[i]=='(' || arr[i]=='{' || arr[i]=='[') stack[++top]=arr[i];
        //close
        else{
            //stack empty - no opening brackets
            if(top==-1){
                printf("false");
                return 0;
            }
            if(arr[i]==')' && stack[top]=='(' || arr[i]=='}' && stack[top]=='{' || arr[i]==']' && stack[top]=='['){
            top--;
        }
        }
    }
    printf("%s",top==-1 ? "true" : "false");
    return 0;
}

//It not neccessary to push open brackets in stack - we can push closing too
//but then we must go in reverse order of opening parenthesis <- 
//({[ --- ]}) : DIRECTION MATTERS