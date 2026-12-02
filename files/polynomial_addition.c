// Add two poly [algo for poly inserted in descending order(exponent)]

#include <stdio.h>

struct poly {
    int coeff;
    int expo;
};

int main(){
    struct poly p1[]={{5,3},{3,2},{7,0}};
    struct poly p2[]={{4,3},{8,2}};
    struct poly p3[6];

    int n1=3,n2=2,i=0,j=0,k=0;

    while(i<n1 && j<n2){
        if(p1[i].expo==p2[j].expo){
            p3[k].coeff=p1[i].coeff+p2[j].coeff;
            p3[k].expo=p1[i].expo;
            i++;
            j++;
            k++;
        }
        else if(p1[i].expo>p2[j].expo){
            p3[k].coeff=p1[i].coeff;
            p3[k].expo=p1[i].expo;
            i++;
            k++;
        }
        else{
            p3[k].coeff=p2[j].coeff;
            p3[k].expo=p2[j].expo;  
            j++;
            k++;
        }
    }
    //both polynomials cannot have remaining elements when the main loop finishes(any one while loop below will execute)
    //...add remaining elements
    while(i<n1){
       p3[k].coeff=p1[i].coeff;
       p3[k].expo=p1[i].expo;
       i++;
       k++;
    }
    while(j<n2){
       p3[k].coeff=p2[j].coeff;
       p3[k].expo=p2[j].expo;
       j++;
       k++;
    }

    for(int i=0;i<k;i++){
        if(i>0) printf("+");
        if(p3[i].coeff == 0) continue;

        printf("%d",p3[i].coeff);
        if(p3[i].expo>0) printf("x");
        if(p3[i].expo>1) printf("^%d",p3[i].expo);
    }
    printf("\n");

    return 0;
}

