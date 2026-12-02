#include <stdio.h>
int main(){
    int a[5]={2,1,3,4,5};
    int n=5;
    //since j=i+1 ...i will go size-1
    for(int i=0;i<n-1;i++){
        int min = i;
        for(int j=i+1;j<n;j++){
            //find the smallest element to swap with earliest idx
            if(a[j]<a[min]){
                min=j;
            }
        }
        int temp=a[i];
        a[i]=a[min];
        a[min]=temp;
    }
    //print sorted arr
    for(int i=0;i<n;i++){
        printf("%d",a[i]);
    }
    printf("\n");
    return 0;
}