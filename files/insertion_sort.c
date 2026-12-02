#include <stdio.h>

int main(){
    int a[]={1,3,2,5,4};
    int n=5;
    for(int i=1;i<n;i++){
        int j=i-1;
        int key=a[i]; //assume greater val - and store it
        while(j>=0 && a[j]>key){
            a[j+1]=a[j]; //shift big elm to right just by one position
            j--; //check more elm to left Eg : 3,5,8,1,2
        }
        a[j+1]=key; //place smallest elm at corr post
    }
    //print elements
    for(int i=0;i<n;i++){
        printf("%d",a[i]);
    }
    printf("\n");
    return 0;
}

//3,5,8,"1",2 : [stop i=3 (1<8)]: 3,5,8,8,2 -> 3,5,5,8,2 -> 3,3,5,8,2 -> 1,3,5,8,2
//[i=4 (2<8)] : 1,3,5,8,"2" -> 1,3,5,8,8 -> 1,3,5,5,8 -> 1,3,3,5,8 ->[i=2>1 STOP] 1,2,3,5,8 ->