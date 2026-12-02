#include <stdio.h>

void merge(int a[],int l, int r,int m){
    int i=l,j=m+1,k=0;
    int temp[100];

    //compare elements of both halves until one half is exhausted
    while(i<=m && j<=r){
        if(a[i]<=a[j]) temp[k++]=a[i++];
        else temp[k++]=a[j++];
    }

    //left over elements
    while(i<=m) temp[k++]=a[i++];
    while(j<=r) temp[k++]=a[j++];

    //copy temp back to a [for inplace sorting]
    for(int x=l,y=0;x<=r;x++){
        a[x]=temp[y++];
    }

}
void mergeSort(int a[],int l,int r){
    if(l<r){
        int m = (l+r)/2;
        mergeSort(a,l,m);
        mergeSort(a,m+1,r);

        merge(a,l,r,m);
    }
}

int main(){
    int a[]={0,2,1,3};
    mergeSort(a,0,3);

    for(int i=0;i<=3;i++){
        printf("%d",a[i]);
    }
    printf("\n");
    return 0;
}


//MERGESORT PART : [0,"2",1,3] =>
//l=0,r=2 : l<r - find mid -> mid=1 : Recurrsion

//l=0,r=(mid) && l=(mid+1),r=3 --i.e-- l=0,r=1(mid) && l=2(mid+1),r=3

//Arr looks like this : [0,2] && [1,3] => 
//{for [0,2]} => l=0,r=1 : l<r - find mid -> mid=0 : Recurrsion again 

//l=0,r=(mid=0) : STOP l!<r ... no mid calc
//pass l=0 and r=1 to merge

//Wait...? how r=1 it must be 0? since r=mid..
//if u notice we passed mid inplace of r - 
//we didnt modified it - we are using old r val ...why use r=0 : when its false for cond

//therfore :[0,2] && [1,3] : MERGE STARTS NOW

//[0,2] &&[1,3] -> cmp 0 and 1 : temp=[0]
//cmp 2 and 1 : temp=[0,1]
//cmp 3 and 2 : temp=[0,1,2]
//left part finish - copy right part left-over elements : [0,1,2,3]
//copy temp back to a : [0,1,2,3]
