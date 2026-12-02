# 📘 Data Structures Lab Programs in C

A complete collection of lab programs covering arrays, searching, sorting, stacks, queues, linked lists, trees and graphs. Every program is followed by its output.

---

## 📑 Index

### 🧮 Arrays and Array-Based Algorithms
- [1. Sparse Matrix and its Triplet Representation](#1-sparse-matrix-and-its-triplet-representation)
- [2. Addition of Two Polynomials Using Arrays](#2-addition-of-two-polynomials-using-arrays)

### 🔍 Searching Techniques
- [3. Linear Search](#3-linear-search)
- [4. Binary Search](#4-binary-search)

### 🔢 Sorting Techniques
- [5. Quick Sort (Hoare Approach)](#5-quick-sort-hoare-approach)
- [6. Merge Sort](#6-merge-sort)
- [7. Selection Sort](#7-selection-sort)
- [8. Insertion Sort](#8-insertion-sort)

### 📚 Stacks and Queues
- [9. Stack Using Array](#9-stack-using-array)
- [10. Queue Using Array](#10-queue-using-array)
- [11. String Reversal Using Stack](#11-string-reversal-using-stack)
- [12. Balanced Parenthesis Using Stack](#12-balanced-parenthesis-using-stack)

### 🔗 Linked Lists
- [13. Singly Linked List: Insertion and Deletion (First, Middle, Last)](#13-singly-linked-list-insertion-and-deletion-first-middle-last)
- [14. Stack Using Linked List](#14-stack-using-linked-list)
- [15. Queue Using Linked List](#15-queue-using-linked-list)

### 🌳 Trees and Graphs
- [16. Binary Tree Traversals (Preorder, Inorder, Postorder)](#16-binary-tree-traversals-preorder-inorder-postorder)
- [17. DFS (Depth First Search)](#17-dfs-depth-first-search)
- [18. BFS (Breadth First Search)](#18-bfs-breadth-first-search)
- [Minimum Spanning Tree (MST) Algorithms](#minimum-spanning-tree-mst-algorithms)

### ➡️ What's Next
- [Part 2](#part-2)

---

# 🧮 Arrays and Array-Based Algorithms

## 1. Sparse Matrix and its Triplet Representation

A sparse matrix is a matrix in which most of the elements [more than half of matrix elements] are zero... The triplet representation of it stores only non-zero elements (and its index). The first row contains the number of rows, columns, and non-zero elements. Matrix positions use **0-based indexing**.

```c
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
    if(cnt<(3*3)) printf("This matrix sparse \n");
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
```

**⚙️ Compile and run**

```bash
// clang filename executable-file-name
// ./executable-file-name

clang "sparse matrix.c" -o sparse
./sparse
```

**📤 Output**

```text
This matrix is sparse 
3 3 4 
0 1 3 
0 2 1 
1 2 1 
2 0 2 
```

[⬆ Back to index](#-index)

---

## 2. Addition of Two Polynomials Using Arrays

This algorithm works for polynomials inserted in descending order of exponent.

```c
// Add two poly [this algo works for poly inserted in descending order(exponent)]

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
```

**📤 Output**

```text
9x^3+11x^2+8
```

[⬆ Back to index](#-index)

---

# 🔍 Searching Techniques

| # | Technique     | Time Complexity |
|---|---------------|-----------------|
| 1 | Linear Search | O(n)            |
| 2 | Binary Search | O(log n)        |

## 3. Linear Search

```c
#include <stdio.h>

int main(){
    int a[5]={9,3,5,6,1};
    int key=3;
    for(int i=0;i<5;i++){
        if(a[i]==key){
            printf("%d found at %d idx\n",key,i);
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
```

**📤 Output**

```text
3 found at 1
```

[⬆ Back to index](#-index)

---

## 4. Binary Search

Binary search works only on a **sorted** array.

```c
// Binary search works only on sorted Array

#include <stdio.h>

int main(){
    int a[5]={10,20,30,40,50};
    int st=0,end=5-1,key=30;
    int found=-1;

    while(st<=end){
        int mid = st+(end-st)/2; //or a bit unoptimized way to write this : (st+end)/2
        
        if(a[mid]==key) {
            printf("%d found at %d idx\n",key,mid);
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
```

**📤 Output**

```text
30 found at 2 idx
```

[⬆ Back to index](#-index)

---

# 🔢 Sorting Techniques

1. Quick Sort
2. Merge Sort
3. Selection Sort
4. Insertion Sort

## 5. Quick Sort (Hoare Approach)

```c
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
```

**📝 Mini Dry Run**

```c
//Eg : [1,5,2,"3",6,7,8] - 3 is mid 
//[low]i->...[mid]...<-j[high]
//i<mid good(1<3) continue similarly j>mid good(8>3)...

//[1,5,2,"3",6,7,8] -> 5<3[false] :  next loop runs
//[1,5,2,"3",6,7,8] -> 3>3[false] : stop - swap [j comes from high to piviot similary i from low to piviot]
//[1,3,2,"5",6,7,8]

//Elements beside mid : they all may be low but not necessary in order 
//after loop we got : [1,3,2,"5",6,7,8]
//use recurrsion to solve internal arrays...
//when only these cond i<high and j>low : means arr not sorted...
//arr sorted STOP : if i reached high(means all elem less till high) : i->high or j reached low (means all elm big till low) : low<-j
```

**📤 Output**

```text
1234567
```

[⬆ Back to index](#-index)

---

## 6. Merge Sort

```c
#include <stdio.h>

void merge(int a[],int l, int r,int m){
    int i=l,j=m+1,k=0;
    int temp[100];

    while(a[i]<a[j]) temp[k++]=a[i++];
    while(a[j]<a[r]) temp[k++]=a[j++];

    //left over elements
    while(i<=m) temp[k++]=a[i++];
    while(j<=r) temp[k++]=a[j++];

    //copy temp back to a [for inplace sorting]
    for(int i=l,k=0;i<=r;i++){
        a[i]=temp[k++];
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
```

**📝 Walkthrough**

```c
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
```

[⬆ Back to index](#-index)

---

## 7. Selection Sort

```c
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
```

**📤 Output**

```text
12345
```

[⬆ Back to index](#-index)

---

## 8. Insertion Sort

```c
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
```

**📝 Dry Run**

```c
//3,5,8,"1",2 : [stop i=3 (1<8)]: 3,5,8,8,2 -> 3,5,5,8,2 -> 3,3,5,8,2 -> 1,3,5,8,2
//[i=4 (2<8)] : 1,3,5,8,"2" -> 1,3,5,8,8 -> 1,3,5,5,8 -> 1,3,3,5,8 ->[i=2>1 STOP] 1,2,3,5,8
```

[⬆ Back to index](#-index)

---

# 📚 Stacks and Queues

## 9. Stack Using Array

```c
#include <stdio.h>
#define MAX 5

int stack[MAX];
int top=-1;

void push(int x){
    if(top==MAX-1) printf("stack overflow");
    //pre-increment since idx initiallized to -1... 
    else{
       stack[++top]=x;
       printf("%d\n",x);
    }
}

void pop(){
   if(top==-1) printf("stack underflow"); //no elem inserted-cant pop
    else{
       printf("%d\n",stack[top]);
       top--;
    } 
}

int main(){
    push(10);
    push(20);
    push(30);
    printf("Popped Elements: \n");
    pop();
}
```

**📤 Output**

```text
10
20
30
Popped Elements: 
30
```

[⬆ Back to index](#-index)

---

## 10. Queue Using Array

```c
#include<stdio.h>
#define MAX 5

int queue[MAX];
int front=0,rear=-1;

//enqueue
void push(int x){
    if(rear==MAX-1) printf("queue overflow");
    else{
        printf("%d\n",x);
        queue[++rear]=x;
    }
}
void pop(){
    if(front>rear) printf("queue underflow");
    else{
        printf("%d\n",queue[front]);
        front++;
    }
}
void display(){
    for(int i=front;i<=rear;i++) printf("%d",queue[i]);
}

int main(){
    push(10);
    push(20);
    push(30);
    printf("Popped Elements: \n");
    pop();
}
```

**📤 Output**

```text
10
20
30
Popped Elements: 
10
```

[⬆ Back to index](#-index)

---

## 11. String Reversal Using Stack

There is no need to print elements inside push or pop here. We only want the elements in the stack, not the internal push/pop operations we apply to reverse the string.

```c
//No need to print elements in push or pop func...we want elements in stack just - not show our internall push pop operations that we are applying to reverse...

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
    //take input from keyboard and store it in str
    fgets(str,MAX,stdin);

    //Skip these char(new-line and end-of-string) - dont push them in char arr 
    //Eg after infput : H E L L O \n \0
    for(int i=0;str[i]!='\0' && str[i]!='\n';i++){
        push(str[i]);
    }

    printf("Reversed string : ");
    display();

    printf("\n");
    return 0;
}
```

**📤 Output**

```text
Enter a string : engineering sucks
Reversed string : skcus gnireenigne
```

[⬆ Back to index](#-index)

---

## 12. Balanced Parenthesis Using Stack

```c
#include <stdio.h>
#define MAX 10

int main(){
    //string s= "({[]})" - since C dosent have strings we use char arr
    char arr[MAX]={'(','{','[',']','}',')','\0'};
    int stack[MAX],top=-1;
    //still we dont reach end push
    for(int i=0;arr[i]!='0';i++){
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
```

[⬆ Back to index](#-index)

---

# 🔗 Linked Lists

## 13. Singly Linked List: Insertion and Deletion (First, Middle, Last)

```c
#include <stdio.h>
#include <stdlib.h>

//typedef gives struct Node a shorter alternative name: Node.
typedef struct Node{
    int data;
    struct Node* next;
} Node;

int countNodes(Node* head){
    int cnt=0;
    while(head!=NULL){
       cnt++;
       head=head->next; 
    }
    return cnt;
}

Node* createNode(int val){
    Node* newNode=malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory Allocation failed");
        return NULL; //if memory allocation fails to prevent segmentation fault
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}
//Insert at front
Node* insertFront(Node* head,int val){
    Node* newNode=createNode(val);
    
    if(head==NULL) return newNode;
    else{
        newNode->next=head;
        head=newNode;
    }
    return newNode;
}

//Insert at last
Node* insertLast(Node* head,int val){
    Node* newNode=createNode(val);

    if(head==NULL) return newNode;
    if(head->next==NULL) head->next=newNode;

    else{
        Node*temp=head;
        while(temp->next!=NULL){
            temp=temp->next;
        }
        temp->next=newNode;
    }
    return head;
}

//Insert at any pos (valid range 1 - n) : 1 based indexing
Node* insertPos(Node*head,int val,int pos){
    int n=countNodes(head);

    if(pos<1 || pos>n+1) {
        printf("Enter a valid position i.e between 1 and %d",n+1);
        return head; //so it stops and dose'nt go to else
    }
    if(pos==1) return insertFront(head,val);
    if(pos==n+1) return insertLast(head,val);
    else{
        Node* newNode=createNode(val);

        Node*temp=head;
        for(int i=1;i<pos-1;i++){
            temp=temp->next;
        }
        Node* cont=temp->next;
        temp->next=newNode;
        newNode->next=cont;
    }
    return head;
}

//delete firstNode
Node* deleteFirst(Node* head){
    if(head==NULL) return NULL;
    Node* del = head;
    //if there is only head then it will be deleted and it will point to NULL
    head=head->next;
    free(del);
    return head;
}

//delete lastNode
Node* deleteLast(Node* head){
    if(head==NULL) return NULL;
    Node*temp = head;
    //we need write this case becauz we check temp->next->next ...but what if temp->next is NULL
    if(head->next==NULL){
        free(head);
        return NULL;
    }
    //stop at second last node
    while(temp->next->next!=NULL){
        temp=temp->next;
    }
    free(temp->next); //delete last node
    temp->next=NULL; //remove dangling pointer [that stores address of already freed node]
    return head;
}

//delete node at a pos rainging between 1-n
Node* deletePos(Node*head,int pos){
    int n=countNodes(head);

    if(pos<1 || pos>n) {
        printf("Enter a valid position i.e between 1 and %d \n",n);
        return head;
    }
    if(pos==1) return deleteFirst(head);
    if(pos==n) return deleteLast(head);
    else{
        Node*temp=head;
        for(int i=1;i<pos-1;i++){
            temp=temp->next;
        }
        Node* del = temp->next;
        temp->next=del->next;
        free(del);
    }
    return head;
}

void display(Node* head) {
    while(head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

//The return type of funcs is node* because we want to keep track of head psition - 
//as we apply diff operations it changes - and we must update it to get correct results

int main(){
    Node* head = malloc(sizeof(Node));

    if(head == NULL) return 1;

    head->data = 10;
    head->next = NULL;
    //update head based on our operations

    head = insertFront(head,0);
    head = insertLast(head,30);
    head = insertPos(head,20,3);

    display(head);

    head = deleteFirst(head);
    head = deleteLast(head);
    head = deletePos(head,2);

    display(head);

    return 0;
}
```

**📤 Output**

```text
0 -> 10 -> 20 -> 30 -> NULL //Dispaly after inserting nodes
10 -> NULL //Display after deleting Nodes
```

[⬆ Back to index](#-index)

---

## 14. Stack Using Linked List

```c
#include <stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node*next;
} Node;

//keep it global so pop can access it - it is pointer not node
//create node requires malloc
Node* top = NULL;

Node* createNode(int val){
    Node* newNode=malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory Allocation failed");
        return NULL; //if memory allocation fails to prevent segmentation fault
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}

Node* push(Node* top,int val){
    Node* newNode=createNode(val);
    if(top==NULL) return newNode;
    else{
        newNode->next=top;
        top=newNode;
    }
    return top;
}

void pop(){
    Node* del = top;
    top=top->next;
    free(del);
}

void display(Node* top) {
    while(top != NULL) {
        printf("%d -> ", top->data);
        top = top->next;
    }
    printf("NULL\n");
}

int main(){
    top = push(top,10);
    top = push(top,20);
    display(top);
    pop();
    display(top);
}
```

**📤 Output**

```text
20 -> 10 -> NULL
10 -> NULL
```

[⬆ Back to index](#-index)

---

## 15. Queue Using Linked List

```c
#include <stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node*next;
} Node;

//keep it global so pop can access it - it is pointer not node
//create node requires malloc
Node* front = NULL;
Node* rear = NULL;

Node* createNode(int val){
    Node* newNode=malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory Allocation failed");
        return NULL; //if memory allocation fails to prevent segmentation fault
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}
//enqueue
Node* push(Node* rear,int val){
    Node* newNode=createNode(val);

    if(newNode==NULL) return rear;
    //if its first node beign inserted at rear(end) then (store its refrence so we can start popping from there)
    if(rear==NULL){
        front=newNode;
        rear=newNode;
        return rear;
    }
    else{
        rear->next=newNode;
        rear=newNode;
    }
    return rear;
}

//dequeue
void pop(){
    Node* del = front;
    if(front==NULL){
        printf("Queue is empty");
        return NULL;
    }
    front=front->next;
    //it means only one node exsist
    if(front==NULL){
        //Queue becomes empty; reset rear to NULL to avoid a dangling pointer(node pointing to freed memory).
        rear=NULL;
    }
    free(del);
}

void display(Node* temp) {
    while(temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main(){
    rear = push(rear,10);
    rear = push(rear,20);
    display(front);
    pop();
    display(front);
}
```

**📤 Output**

```text
10 -> 20 -> NULL
NULL
```

[⬆ Back to index](#-index)

---

# 🌳 Trees and Graphs

## 16. Binary Tree Traversals (Preorder, Inorder, Postorder)

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* left,*right;
} Node;

//Creating the BST using the given array

Node* createNode(int val){
    Node* newNode = malloc(sizeof(Node));
    newNode->data=val;
    newNode->left=newNode->right=NULL;
    return newNode;
}

Node* insert(Node* root,int val){
    if(root == NULL){
       root = createNode(val);
    }
    else if(val<root->data) {
      root->left=insert(root->left,val);
    }
    else{
      root->right=insert(root->right,val);  
    }
    return root;
}

//Traversals

void inorder(Node* root){
    //stop when reached trees leaft node - no print [no recuursion] - no segmentaion fault(accessing invalid memory i.e NULL)
    if(root == NULL) return;

    printf("%d ",root->data);
    inorder(root->left);
    inorder(root->right);
}

void preorder(Node* root){
    if(root == NULL) return;

    preorder(root->left);
    printf("%d ",root->data);
    preorder(root->right);
}

void postorder(Node* root){
    if(root == NULL) return;

    postorder(root->left);
    postorder(root->right);
    printf("%d ",root->data);
}

int main(){
    int a[7]={10,30,40,20,50,70,60};
    //creating BST
    Node* root=NULL;
    for(int i=0;i<7;i++){
        root= insert(root, a[i]);
    }
     //Traversals

    //printf("inorder: ")
    inorder(root);
   // printf("\n");
   // printf("preorder: ")
    preorder(root);
   // printf("\n");
   // printf("postorder: ")
    postorder(root);
   // printf("\n");
}
```

**📤 Output**

```text
inorder: 10 30 20 40 50 70 60 
preorder: 10 20 30 40 50 60 70 
postorder: 20 60 70 50 40 30 10
```

[⬆ Back to index](#-index)

---

## Graph Traversal Algorithms

1. **Traversal:** Visiting all reachable nodes.
2. **Pathfinding:** Finding a route from one particular node to another.

> BFS finds the shortest path in an unweighted graph, meaning every edge has equal cost.

## 17. DFS (Depth First Search)

```c
#include <stdio.h>
#define MAX 5

//Adjacency matrix to represent graph : 0 means disconnected, 1 means connected 
//eg graph : we have 4 nodes
int a[MAX][MAX]={
    {0,1,0,1}, // 0 → 1, 3
    {1,0,0,1}, // 1 → 0, 3
    {0,0,0,1}, // 2 → 3
    {1,1,1,0}  // 3 → 0, 1, 2
};
int visited[MAX]={0};

//u is. node and u is its neighbour
void dfs(int v){
    printf("%d",v);
    visited[v]=1;
    for(int u=0;u<MAX;u++){
        if(a[v][u] && !visited[u]) dfs(u);
    }
}

int main(){
    dfs(0); //start at 0 node and give path [covering all neighbours]
    return 0;
}

/*
Graph :
       0
      / \
     1   3
      \ /
       2
*/
```

**📤 Output**

```text
0132
```

[⬆ Back to index](#-index)

---

## 18. BFS (Breadth First Search)

```c
#include<stdio.h>
#define MAX 5

int a[MAX][MAX]={
    {0,1,0,1}, // 0 → 1, 3
    {1,0,0,1}, // 1 → 0, 3
    {0,0,0,1}, // 2 → 3
    {1,1,1,0}  // 3 → 0, 1, 2
};

int visited[MAX]={0};

void bfs(int v){
    int queue[MAX],front=0,rear=-1;
    visited[v]=1;
    queue[++rear]=v;
    while(front<=rear){
        int u = queue[front];
        printf("%d",u);
        //visit neighbours of u [i.e v]
        for(int i=0;i<MAX;i++){
            if(a[u][i]&&!visited[i]){
                visited[i]=1;
                queue[++rear]=i;
            }
        }
        front++;
    }
}

int main(){
    bfs(0);
}
//This is a coincidence we got same Traversal for both Dfs and Bfs
```

**📤 Output**

```text
0132
```

[⬆ Back to index](#-index)

---

## Minimum Spanning Tree (MST) Algorithms

| Problem | Goal | Example |
|---------|------|---------|
| **Shortest Path** | Find the minimum-cost path between two specific vertices | Dijkstra |
| **MST** | Connect all vertices in a graph with the minimum possible total edge weight, without forming cycles | Prim, Kruskal |

[⬆ Back to index](#-index)

---

# Part 2

> ...