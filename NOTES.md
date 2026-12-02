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

A sparse matrix is a matrix in which most of the elements [more than half of matrix elements] are zero. The triplet representation stores only the non-zero elements along with their positions. Its first row holds the number of rows, columns, and non-zero elements. Matrix positions use **0-based indexing**.

```c
#include <stdio.h>

int main(){
    int arr[3][3]={ {0,3,1},
                    {0,0,1},
                    {2,0,0} };

    // i, j are loop indices; cnt counts non-zero elements.
    // k starts from 1 because row 0 of the triplet matrix t is reserved for the summary info
    int cnt=0,i=0,j=0,k=1;

    // Step 1: count the non-zero elements to decide whether the matrix is sparse

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(arr[i][j]!=0) cnt++;
        }
    }
    // This program treats the matrix as sparse when it has fewer non-zero elements than total elements
    if(cnt<(3*3)) printf("This matrix sparse \n");
    else{
      printf("This matrix is not sparse \n");  
    }

    // Step 2: build the triplet representation

    // The 3x3 matrix has 9 elements, so t needs at most 9 data rows + 1 info row = 10 rows.
    // (In the worst case every element is non-zero, so we allocate for that.)
    // Each row of t stores : [row index, column index, value]
    int t[10][3];

    // First row stores the summary : total rows, total columns, number of non-zero elements
    t[0][0]=3;
    t[0][1]=3;
    t[0][2]=cnt;

    // Store every non-zero value together with its row and column index
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(arr[i][j]!=0){
                t[k][0]=i;
                t[k][1]=j;
                t[k][2]=arr[i][j];
                k++; // move to the next row of t
            }
        }
    }

    // Step 3: print the triplet matrix t

    // Number of data rows = number of non-zero elements = cnt (plus the info row, hence i<=cnt)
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

This algorithm works for polynomials whose terms are stored in descending order of exponent.

```c
// Adds two polynomials.
// Both polynomials must have their terms stored in descending order of exponent.

#include <stdio.h>

// One term of a polynomial, e.g. 5x^3 -> coeff=5, expo=3
struct poly {
    int coeff;
    int expo;
};

int main(){
    struct poly p1[]={{5,3},{3,2},{7,0}};  // 5x^3 + 3x^2 + 7
    struct poly p2[]={{4,3},{8,2}};        // 4x^3 + 8x^2
    struct poly p3[6];                     // result (n1+n2 is the maximum possible number of terms)

    // i -> current term in p1, j -> current term in p2, k -> next free slot in p3
    int n1=3,n2=2,i=0,j=0,k=0;

    // Walk through both polynomials together (like the merge step of merge sort)
    while(i<n1 && j<n2){
        // Same exponent : add the coefficients and move both pointers
        if(p1[i].expo==p2[j].expo){
            p3[k].coeff=p1[i].coeff+p2[j].coeff;
            p3[k].expo=p1[i].expo;
            i++;
            j++;
            k++;
        }
        // p1 has the higher exponent : copy its term as it is
        else if(p1[i].expo>p2[j].expo){
            p3[k].coeff=p1[i].coeff;
            p3[k].expo=p1[i].expo;
            i++;
            k++;
        }
        // p2 has the higher exponent : copy its term as it is
        else{
            p3[k].coeff=p2[j].coeff;
            p3[k].expo=p2[j].expo;  
            j++;
            k++;
        }
    }
    // When the main loop ends, at most one polynomial still has terms left,
    // so only one of the two loops below will actually run.
    // Copy the remaining terms of that polynomial.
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

    // Print the result in the form 9x^3+11x^2+8
    for(int i=0;i<k;i++){
        if(i>0) printf("+");
        if(p3[i].coeff == 0) continue;

        printf("%d",p3[i].coeff);
        if(p3[i].expo>0) printf("x");       // exponent 0 is a constant, so no "x"
        if(p3[i].expo>1) printf("^%d",p3[i].expo); // exponent 1 is written as just "x"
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

Checks every element one by one from the start until the key is found.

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
            // Print "not found" only after we have checked the LAST element (index size-1)
            // and still had no match.
            // Without this condition, the message would be printed for every element that does not match.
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
// Binary search works only on a sorted array

#include <stdio.h>

int main(){
    int a[5]={10,20,30,40,50};
    int st=0,end=5-1,key=30;   // st and end mark the part of the array we are still searching
    int found=-1;              // -1 means "not found yet"

    while(st<=end){
        int mid = st+(end-st)/2; // same as (st+end)/2, but this form avoids integer overflow for large indices
        
        if(a[mid]==key) {
            printf("%d found at %d idx\n",key,mid);
            found=1;
            break;
        }
        // a[mid] is smaller than the key. Since the array is sorted, the key must be in the right half,
        // so we move st past mid. The next mid will then be closer to the key.
        else if(a[mid]<key) st=mid+1;
        // a[mid] is bigger than the key, so the key must be in the left half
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
    int i=low,j=high;   // i scans from the left, j scans from the right
    while(i<=j){
        int piviot = a[(low+high)/2];   // the pivot is the middle element

        while(a[i]<piviot) i++;   // skip elements on the left that are already smaller than the pivot
        while(a[j]>piviot) j--;   // skip elements on the right that are already bigger than the pivot

        // a[i] is >= pivot and a[j] is <= pivot : they are on the wrong sides, so swap them
        if(i<=j){
            int temp=a[i];
            a[i]=a[j];
            a[j]=temp;

            i++;
            j--;
        }
    }

    // After the loop, the array is split into a left part (low..j) and a right part (i..high).
    // Sort each part recursively, but only if it has more than one element.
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
// Example : [1,5,2,"3",6,7,8]   -> the pivot is the middle element, 3
//
// i starts at the left end (low) and moves right.
// j starts at the right end (high) and moves left.
//
// Moving i : 1<3 (true, move on) -> 5<3 (false, STOP at 5)
// Moving j : 8>3, 7>3, 6>3 (all true, move on) -> 3>3 (false, STOP at 3)
//
// 5 is on the left but belongs to the right side, and 3 is on the right but belongs to the left side.
// So swap them : [1,3,2,"5",6,7,8]
//
// The elements on each side of the middle are now smaller / bigger than the pivot,
// but they are not necessarily in order yet.
// So we use recursion to sort the left part and the right part separately.
//
// When do we stop recursing?
// - The right part needs sorting only while i<high. If i has reached high, that part is already done.
// - The left part needs sorting only while j>low. If j has reached low, that part is already done.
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

// Merges two sorted halves of the array : [l..m] and [m+1..r]
void merge(int a[],int l, int r,int m){
    int i=l,j=m+1,k=0;   // i -> left half, j -> right half, k -> position in temp
    int temp[100];       // temporary array to hold the merged result

    // Compare the front elements of both halves and move the smaller one into temp.
    // Checking i<=m and j<=r keeps us inside each half, so we never read out of bounds.
    while(i<=m && j<=r){
        if(a[i]<=a[j]) temp[k++]=a[i++];
        else temp[k++]=a[j++];
    }

    // Copy the left-over elements (only one of the two halves can have any left)
    while(i<=m) temp[k++]=a[i++];
    while(j<=r) temp[k++]=a[j++];

    // Copy temp back into a, so the array is sorted in place
    for(int i=l,k=0;i<=r;i++){
        a[i]=temp[k++];
    }

}
void mergeSort(int a[],int l,int r){
    if(l<r){                       // a single element (l==r) is already sorted, so we stop
        int m = (l+r)/2;           // find the middle
        mergeSort(a,l,m);          // sort the left half
        mergeSort(a,m+1,r);        // sort the right half

        merge(a,l,r,m);            // merge the two sorted halves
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
// Example : [0,2,1,3]
//
// DIVIDE PART
// mergeSort(l=0, r=3) : l<r is true -> mid = 1
//   -> left half  : l=0, r=1  -> [0,2]
//   -> right half : l=2, r=3  -> [1,3]
//
// Take the left half [0,2] : l=0, r=1 -> mid = 0
//   -> mergeSort(l=0, r=0) : l<r is false, so it stops (one element, nothing to split)
//   -> mergeSort(l=1, r=1) : l<r is false, so it stops
//   -> merge the two single elements into [0,2]
// The right half [1,3] is split and merged in the same way.
//
// Note : in the merge() call we pass the ORIGINAL r of that call (not mid).
// Recursion changes r only for the smaller calls below, so each merge still sees the full range it must merge.
//
// MERGE PART : [0,2] and [1,3]
// compare 0 and 1 -> take 0 : temp=[0]
// compare 2 and 1 -> take 1 : temp=[0,1]
// compare 2 and 3 -> take 2 : temp=[0,1,2]
// the left half is finished -> copy the left-over of the right half (3) : temp=[0,1,2,3]
// copy temp back into a : [0,1,2,3]
```

[⬆ Back to index](#-index)

---

## 7. Selection Sort

Repeatedly finds the smallest element in the unsorted part and swaps it to the front.

```c
#include <stdio.h>
int main(){
    int a[5]={2,1,3,4,5};
    int n=5;
    // i only needs to go up to n-2, because the last element is automatically in place
    // (j starts at i+1, so there is nothing left to compare after the second-last element)
    for(int i=0;i<n-1;i++){
        int min = i;   // assume the element at i is the smallest
        for(int j=i+1;j<n;j++){
            // look for a smaller element in the rest of the array
            if(a[j]<a[min]){
                min=j;
            }
        }
        // swap the smallest element into position i
        int temp=a[i];
        a[i]=a[min];
        a[min]=temp;
    }
    // print the sorted array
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

Picks one element at a time and inserts it into its correct place among the already-sorted elements on its left.

```c
#include <stdio.h>

int main(){
    int a[]={1,3,2,5,4};
    int n=5;
    for(int i=1;i<n;i++){
        int j=i-1;       // j points at the last element of the sorted part
        int key=a[i];    // the element we want to insert; saved because shifting will overwrite a[i]
        while(j>=0 && a[j]>key){
            a[j+1]=a[j]; // shift the bigger element one position to the right
            j--;         // keep checking the elements further left, e.g. 3,5,8,1,2
        }
        a[j+1]=key;      // put the key in the gap that was created
    }
    // print the sorted array
    for(int i=0;i<n;i++){
        printf("%d",a[i]);
    }
    printf("\n");
    return 0;
}
```

**📝 Dry Run**

```c
// Example : 3,5,8,1,2   (the sorted part is 3,5,8 and the key is 1)
//
// i=3, key=1 : 1 is smaller than 8, so shift the bigger elements right, one step at a time
//   3,5,8,8,2 -> 3,5,5,8,2 -> 3,3,5,8,2 -> then place the key at the front : 1,3,5,8,2
//
// i=4, key=2 : 2 is smaller than 8, so shift again
//   1,3,5,8,8 -> 1,3,5,5,8 -> 1,3,3,5,8 -> the next element on the left (1) is smaller than 2, so STOP
//   place the key after it : 1,2,3,5,8
```

[⬆ Back to index](#-index)

---

# 📚 Stacks and Queues

## 9. Stack Using Array

A stack follows **LIFO** (Last In, First Out) : the last element pushed is the first one popped.

```c
#include <stdio.h>
#define MAX 5   // maximum number of elements the stack can hold

int stack[MAX];
int top=-1;     // -1 means the stack is empty

void push(int x){
    // top is at the last index : no space left
    if(top==MAX-1) printf("stack overflow");
    // pre-increment (++top) because top starts at -1 :
    // first move top to the next free index, then store the value there
    else{
       stack[++top]=x;
       printf("%d\n",x);
    }
}

void pop(){
   if(top==-1) printf("stack underflow"); // the stack is empty, so there is nothing to pop
    else{
       printf("%d\n",stack[top]);   // print the top element...
       top--;                       // ...then remove it by moving top down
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

A queue follows **FIFO** (First In, First Out) : the first element added is the first one removed.

```c
#include<stdio.h>
#define MAX 5   // maximum number of elements the queue can hold

int queue[MAX];
int front=0,rear=-1;   // front -> next element to remove, rear -> last element added (-1 means empty)

// enqueue : add an element at the rear
void push(int x){
    if(rear==MAX-1) printf("queue overflow");   // rear is at the last index : no space left
    else{
        printf("%d\n",x);
        queue[++rear]=x;
    }
}
// dequeue : remove an element from the front
void pop(){
    if(front>rear) printf("queue underflow");   // front has passed rear : the queue is empty
    else{
        printf("%d\n",queue[front]);
        front++;
    }
}
// print all elements currently in the queue, from front to rear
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

Characters are pushed in order and read back from the top, so they come out reversed.

```c
// We do not print inside push or pop here.
// We only want the characters stored in the stack, not the push/pop steps used internally to reverse the string.

#include <stdio.h>
#define MAX 20

int stack[MAX];
int top=-1;

void push(int x){
    if(top==MAX-1) printf("stack overflow");
    // pre-increment because top starts at -1 :
    // first move top to the next free index, then store the value there
    else{
       stack[++top]=x;
       //printf("%c",x);
    }
}

void pop(){
   if(top==-1) printf("stack underflow"); // the stack is empty, so there is nothing to pop
    else{
       //printf("%c",stack[top]);
       top--;
    } 
}

// Print the stack from top to bottom : this gives the reversed string
void display(){
    for(int i=top;i>=0;i--) printf("%c",stack[i]);
}

int main(){
    char str[MAX];
    printf("Enter a string : ");
    // read a line from the keyboard and store it in str
    fgets(str,MAX,stdin);

    // Stop at the new-line ('\n') and end-of-string ('\0') characters : do not push them
    // Example of what fgets stores for "HELLO" : H E L L O \n \0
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

Checks that every opening bracket has a matching closing bracket in the correct order.

```c
#include <stdio.h>
#define MAX 10

int main(){
    // The string "({[]})" is stored as a char array, because C has no built-in string type
    char arr[MAX]={'(','{','[',']','}',')','\0'};
    int stack[MAX],top=-1;
    // go through the characters until we reach the end of the array
    for(int i=0;arr[i]!='\0';i++){
        // opening bracket : push it onto the stack
        if(arr[i]=='(' || arr[i]=='{' || arr[i]=='[') stack[++top]=arr[i];
        // closing bracket : it must match the most recent opening bracket (the top of the stack)
        else{
            // stack is empty : there is no opening bracket to match this one
            if(top==-1){
                printf("false");
                return 0;
            }
            // if the top of the stack is the matching opening bracket, remove (pop) it
            if(arr[i]==')' && stack[top]=='(' || arr[i]=='}' && stack[top]=='{' || arr[i]==']' && stack[top]=='['){
            top--;
        }
        }
    }
    // balanced only if every opening bracket was matched, i.e. the stack is empty at the end
    printf("%s",top==-1 ? "true" : "false");
    return 0;
}

// Alternative approach : we can also push the closing brackets instead of the opening ones,
// but then the string must be read in reverse order (from right to left).
// ({[ --- ]}) : DIRECTION MATTERS
```

**📤 Output**

```text
true
```

[⬆ Back to index](#-index)

---

# 🔗 Linked Lists

## 13. Singly Linked List: Insertion and Deletion (First, Middle, Last)

```c
#include <stdio.h>
#include <stdlib.h>

// typedef gives "struct Node" a shorter name : Node
typedef struct Node{
    int data;             // value stored in the node
    struct Node* next;    // address of the next node (NULL for the last node)
} Node;

// Count the number of nodes in the list
int countNodes(Node* head){
    int cnt=0;
    while(head!=NULL){
       cnt++;
       head=head->next; 
    }
    return cnt;
}

// Create a new node holding val
Node* createNode(int val){
    Node* newNode=malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory Allocation failed");
        return NULL; // memory allocation failed : return NULL to prevent a segmentation fault later
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}
// Insert at the front
Node* insertFront(Node* head,int val){
    Node* newNode=createNode(val);
    
    if(head==NULL) return newNode;   // empty list : the new node becomes the head
    else{
        newNode->next=head;          // link the new node to the old head
        head=newNode;
    }
    return newNode;                  // the new node is now the head
}

// Insert at the end
Node* insertLast(Node* head,int val){
    Node* newNode=createNode(val);

    if(head==NULL) return newNode;                    // empty list : the new node becomes the head
    if(head->next==NULL) head->next=newNode;          // only one node : attach after it

    else{
        Node*temp=head;
        while(temp->next!=NULL){     // walk to the last node
            temp=temp->next;
        }
        temp->next=newNode;          // attach the new node after it
    }
    return head;
}

// Insert at any position (valid range 1 to n+1) : 1-based indexing
Node* insertPos(Node*head,int val,int pos){
    int n=countNodes(head);

    if(pos<1 || pos>n+1) {
        printf("Enter a valid position i.e between 1 and %d",n+1);
        return head; // return here so the code below does not run for an invalid position
    }
    if(pos==1) return insertFront(head,val);     // position 1 is the front
    if(pos==n+1) return insertLast(head,val);    // position n+1 is the end
    else{
        Node* newNode=createNode(val);

        Node*temp=head;
        for(int i=1;i<pos-1;i++){    // stop at the node just BEFORE the position
            temp=temp->next;
        }
        Node* cont=temp->next;       // remember the rest of the list
        temp->next=newNode;          // link the previous node to the new node
        newNode->next=cont;          // link the new node to the rest of the list
    }
    return head;
}

// Delete the first node
Node* deleteFirst(Node* head){
    if(head==NULL) return NULL;
    Node* del = head;
    // if head is the only node, head->next is NULL, so the list becomes empty
    head=head->next;
    free(del);
    return head;
}

// Delete the last node
Node* deleteLast(Node* head){
    if(head==NULL) return NULL;
    Node*temp = head;
    // Special case : only one node. We handle it separately because the loop below
    // checks temp->next->next, which is invalid when temp->next is NULL.
    if(head->next==NULL){
        free(head);
        return NULL;
    }
    // stop at the second-last node
    while(temp->next->next!=NULL){
        temp=temp->next;
    }
    free(temp->next);  // delete the last node
    temp->next=NULL;   // clear the dangling pointer (it still holds the address of the freed node)
    return head;
}

// Delete the node at a position between 1 and n
Node* deletePos(Node*head,int pos){
    int n=countNodes(head);

    if(pos<1 || pos>n) {
        printf("Enter a valid position i.e between 1 and %d \n",n);
        return head;
    }
    if(pos==1) return deleteFirst(head);    // position 1 is the first node
    if(pos==n) return deleteLast(head);     // position n is the last node
    else{
        Node*temp=head;
        for(int i=1;i<pos-1;i++){    // stop at the node just BEFORE the one to delete
            temp=temp->next;
        }
        Node* del = temp->next;      // the node to delete
        temp->next=del->next;        // skip over it
        free(del);
    }
    return head;
}

// Print the list from head to the end
void display(Node* head) {
    while(head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

// The functions above return Node* because the head can change after an operation
// (for example, inserting or deleting at the front).
// We must save the returned value back into head to keep the list correct.

int main(){
    Node* head = malloc(sizeof(Node));

    if(head == NULL) return 1;

    head->data = 10;
    head->next = NULL;
    // always update head with the value returned by each operation

    head = insertFront(head,0);     // 0 -> 10
    head = insertLast(head,30);     // 0 -> 10 -> 30
    head = insertPos(head,20,3);    // 0 -> 10 -> 20 -> 30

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

Here the head of the list acts as the top of the stack, so both push and pop work at the front.

```c
#include <stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node*next;
} Node;

// top is global so that pop() can access it.
// It is a pointer to the top node, not a node itself (nodes are created with malloc).
Node* top = NULL;

// Create a new node holding val
Node* createNode(int val){
    Node* newNode=malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory Allocation failed");
        return NULL; // memory allocation failed : return NULL to prevent a segmentation fault later
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}

// Push : the new node becomes the new top
Node* push(Node* top,int val){
    Node* newNode=createNode(val);
    if(top==NULL) return newNode;   // empty stack : the new node is the only node
    else{
        newNode->next=top;          // point the new node at the old top
        top=newNode;                // the new node becomes the top
    }
    return top;
}

// Pop : remove the top node
void pop(){
    Node* del = top;
    top=top->next;
    free(del);
}

// Print the stack from top to bottom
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

Insertion happens at the **rear** and removal at the **front**, so both operations take constant time.

```c
#include <stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node*next;
} Node;

// front and rear are global so that push() and pop() can both access them.
// They are pointers to nodes, not nodes themselves (nodes are created with malloc).
// front -> the node to remove next, rear -> the node added last
Node* front = NULL;
Node* rear = NULL;

// Create a new node holding val
Node* createNode(int val){
    Node* newNode=malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory Allocation failed");
        return NULL; // memory allocation failed : return NULL to prevent a segmentation fault later
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}
// enqueue : add a node at the rear
Node* push(Node* rear,int val){
    Node* newNode=createNode(val);

    if(newNode==NULL) return rear;   // node creation failed : leave the queue unchanged
    // The first node inserted is both the front and the rear.
    // We store its reference in front so we know where to start removing from.
    if(rear==NULL){
        front=newNode;
        rear=newNode;
        return rear;
    }
    else{
        rear->next=newNode;   // link the old rear to the new node
        rear=newNode;         // the new node is now the rear
    }
    return rear;
}

// dequeue : remove the node at the front
void pop(){
    Node* del = front;
    if(front==NULL){
        printf("Queue is empty");
        return;
    }
    front=front->next;
    // If front is NULL now, the node we removed was the only one.
    if(front==NULL){
        // The queue is now empty, so reset rear to NULL.
        // Otherwise rear would be a dangling pointer to the freed node.
        rear=NULL;
    }
    free(del);
}

// Print the queue from front to rear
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
20 -> NULL
```

[⬆ Back to index](#-index)

---

# 🌳 Trees and Graphs

## 16. Binary Tree Traversals (Preorder, Inorder, Postorder)

| Traversal | Order of visiting |
|-----------|-------------------|
| Preorder  | Root → Left → Right |
| Inorder   | Left → Root → Right |
| Postorder | Left → Right → Root |

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* left,*right;   // left and right children
} Node;

// Creating the BST (Binary Search Tree) from the given array

// Create a new node with no children
Node* createNode(int val){
    Node* newNode = malloc(sizeof(Node));
    newNode->data=val;
    newNode->left=newNode->right=NULL;
    return newNode;
}

// Insert a value into the BST :
// smaller values go to the left, bigger (or equal) values go to the right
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

// Traversals

void inorder(Node* root){
    // Stop when we go past a leaf node (root is NULL).
    // Returning here prevents further recursion and a segmentation fault from accessing NULL.
    if(root == NULL) return;

    inorder(root->left);       // 1. visit the left subtree
    printf("%d ",root->data);  // 2. visit the root
    inorder(root->right);      // 3. visit the right subtree
}

void preorder(Node* root){
    if(root == NULL) return;

    printf("%d ",root->data);  // 1. visit the root
    preorder(root->left);      // 2. visit the left subtree
    preorder(root->right);     // 3. visit the right subtree
}

void postorder(Node* root){
    if(root == NULL) return;

    postorder(root->left);     // 1. visit the left subtree
    postorder(root->right);    // 2. visit the right subtree
    printf("%d ",root->data);  // 3. visit the root
}

int main(){
    int a[7]={10,30,40,20,50,70,60};
    // build the BST by inserting the array elements one by one
    Node* root=NULL;
    for(int i=0;i<7;i++){
        root= insert(root, a[i]);
    }
     // Traversals

    printf("inorder: ");
    inorder(root);
    printf("\n");
    printf("preorder: ");
    preorder(root);
    printf("\n");
    printf("postorder: ");
    postorder(root);
    printf("\n");
}
```

**📤 Output**

```text
inorder: 10 20 30 40 50 60 70 
preorder: 10 30 20 40 50 70 60 
postorder: 20 60 70 50 40 30 10
```

[⬆ Back to index](#-index)

---

## Graph Traversal Algorithms

1. **Traversal:** Visiting all reachable nodes.
2. **Pathfinding:** Finding a route from one particular node to another.

> BFS finds the shortest path in an unweighted graph, meaning every edge has equal cost.

## 17. DFS (Depth First Search)

DFS goes as deep as possible along one path before backtracking. It uses recursion (the call stack).

```c
#include <stdio.h>
#define MAX 4

// Adjacency matrix to represent the graph : 1 means the two nodes are connected, 0 means they are not.
// Example graph : we have 4 nodes (0 to 3)
int a[MAX][MAX]={
    {0,1,0,1}, // 0 → 1, 3
    {1,0,0,1}, // 1 → 0, 3
    {0,0,0,1}, // 2 → 3
    {1,1,1,0}  // 3 → 0, 1, 2
};
int visited[MAX]={0};   // visited[x]=1 once node x has been visited, so we never visit it twice

// v is the current node and u is each of its neighbours
void dfs(int v){
    printf("%d",v);
    visited[v]=1;
    for(int u=0;u<MAX;u++){
        // go to every neighbour that is connected to v and not visited yet
        if(a[v][u] && !visited[u]) dfs(u);
    }
}

int main(){
    dfs(0); // start at node 0 and visit every node reachable from it
    return 0;
}

/*
Graph :
      0
     / \
    1---3---2
*/
```

**📤 Output**

```text
0132
```

[⬆ Back to index](#-index)

---

## 18. BFS (Breadth First Search)

BFS visits all neighbours of a node first, then moves to the next level. It uses a queue.

```c
#include<stdio.h>
#define MAX 4

// Adjacency matrix : 1 means connected, 0 means not connected (same graph as in DFS)
int a[MAX][MAX]={
    {0,1,0,1}, // 0 → 1, 3
    {1,0,0,1}, // 1 → 0, 3
    {0,0,0,1}, // 2 → 3
    {1,1,1,0}  // 3 → 0, 1, 2
};

int visited[MAX]={0};   // visited[x]=1 once node x has been added to the queue

void bfs(int v){
    int queue[MAX],front=0,rear=-1;
    visited[v]=1;            // mark the start node as visited...
    queue[++rear]=v;         // ...and add it to the queue
    while(front<=rear){      // continue until the queue is empty
        int u = queue[front];   // take the node at the front of the queue
        printf("%d",u);
        // add all unvisited neighbours of u to the queue
        for(int i=0;i<MAX;i++){
            if(a[u][i]&&!visited[i]){
                visited[i]=1;
                queue[++rear]=i;
            }
        }
        front++;             // remove u from the queue
    }
}

int main(){
    bfs(0);
}
// It is a coincidence that DFS and BFS give the same traversal for this graph.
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