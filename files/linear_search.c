#include <stdio.h>

int main(){
    int a[5]={9,3,5,6,1};
    int key=3;
    for(int i=0;i<5;i++){
        if(a[i]==key){
            printf("%d found at %d \n",key,i);
            break;
        }
        else{
            //we checkd every element and are at last index [size-1] but key not found [now print msg]
            //without cond : at every element that does not mathces key it will return msg
            if(i==5-1) printf("key not found"); 
        }
    }
    return 0;
}