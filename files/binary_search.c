// Binary search works only on sorted Array

#include <stdio.h>

int main(){
    int a[5]={10,20,30,40,50};
    int st=0,end=5-1,key=30;
    int found=-1;

    while(st<=end){
        int mid = st+(end-st)/2; //or a bit unoptimized way to write this : (end-st)/2
        
        if(a[mid]==key) {
            printf("%d found at %d \n",key,mid);
            found=1;
            break;
        }
        //oh! i am at val small than key...key will be right (since arr is sorted) - 
        //moving st will update mid in next iteration : so mid will be close to our key
        else if(a[mid]<key) st=mid+1;
        else{
            end=mid-1;
        }
    }
    if(found==-1) printf("key not found"); 
    return 0;
}