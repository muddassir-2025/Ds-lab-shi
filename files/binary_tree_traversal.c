# include <stdio.h>
# include <stdlib.h>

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

//inorder : left -> root -> right
void inorder(Node* root){
    //stop when reached trees leaft node - no print [no recuursion] - no segmentaion fault(accessing invalid memory i.e NULL)
    if(root == NULL) return;

    inorder(root->left);
    printf("%d ",root->data);
    inorder(root->right);
}

//preorder : root -> left -> right
void preorder(Node* root){
    if(root == NULL) return;

    printf("%d ",root->data);
    preorder(root->left);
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