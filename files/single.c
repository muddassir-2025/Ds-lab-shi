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