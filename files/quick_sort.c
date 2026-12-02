#include <stdio.h>

void quickSort(int a[],int low, int high){
    int i=low,j=high;
    while(i<=j){
        int piviot = a[(low+high)/2];

        while(a[i]<piviot) i++;
        while(a[j]>piviot) j--;

        if(i<=j){
            int temp=a[i];
            a[i]=a[j];
            a[j]=temp;

            i++;
            j--;
        }
    }

    if(i<high)quickSort(a,i,high);
    if(j>low)quickSort(a,low,j);
}

int main(){
    int a[7]={1,5,2,3,6,7,8};
    quickSort(a,0,7-1);
    for(int i=0;i<7;i++){
        printf("%d",a[i]);
    }
    printf("\n");
    return 0;
}

//Eg : [1,5,2,"3",6,7,8] - 3 is mid 
//[low]i->...[mid]...<-j[high]
//i<mid good(1<3) continue similarly j>mid good(8>3)...

//[1,5,2,"3",6,7,8] -> 5<3[false] :  next loop runs
//[1,5,2,"3",6,7,8] -> 3>3[false] : stop - swap [j comes from high to piviot similary i from low to piviot]
//[1,3,2,"5",6,7,8]

//Elements beside mid : they all may be low but not necessary in order 
//after loop we got : [1,3,2,"5",6,7,8]
//use recurrsion to solve internal arrays...
