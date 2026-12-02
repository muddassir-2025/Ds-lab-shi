#include <stdio.h>

int main(){
    int arr[3][3]={ {0,3,1},
                    {0,0,1},
                    {2,0,0} };

    //i,j,k are indicies...k starts from 1 becauz we are using first row of t for info
    int cnt=0,i=0,j=0,k=1;

    //Identifying if matrix is sparse

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(arr[i][j]!=0) cnt++;
        }
    }
    if(cnt<(3*3)) printf("This matrix is sparse \n");
    else{
      printf("This matrix is not sparse \n");  
    }

    //Triplet representation

    //3*3 = 9 elements : rows must be > total no of elements for safe side (the matrix can have all values as non zero)
    //[ In row we store non zero element and its index ] 
    int t[10][3];

    //first row stores no. of non-zero rows,cols and elements
    t[0][0]=3;
    t[0][1]=3;
    t[0][2]=cnt;

    //store non-zero vals and their indicies
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(arr[i][j]!=0){
                t[k][0]=i;
                t[k][1]=j;
                t[k][2]=arr[i][j];
                k++; //increment t matrix row idx
            }
        }
    }

    //print t matrix [Triplet representation]

    //no. of rows = no. of non-zero elements = cnt
    for(int i=0;i<=cnt;i++){
        printf("%d %d %d \n", t[i][0], t[i][1], t[i][2]);
    }

    return 0;
}

