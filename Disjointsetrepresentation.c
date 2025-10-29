#include<stdio.h>
#include<stdlib.h>
// Structure representing an element (node) of a set
struct node
{
int value;            // Element value
struct rep* repptr;   // Pointer to the representative of its set
struct node* next;    // Pointer to the next element in the set
};
// Structure representing the representative (header) of a set
struct rep
{
struct node*head;   // Pointer to the first node in the set
struct node*tail;   // Pointer to the last node in the set
};
// Structure used for directory (mapping between key and node pointer)
struct nodaddr
{
int key;                  // Key or value of the element
struct node* obj_node_ptr;// Pointer to the node representing the element
struct nodaddr* next;     // Pointer to the next directory entry
};
struct nodaddr* ndr=0;// Global pointer to the start of the directory list
void makeset(int a)
{
struct nodaddr*t=(struct nodaddr*)malloc(sizeof(struct nodaddr));
struct rep* newset=(struct rep*)malloc(sizeof(struct rep));
struct node * n=(struct node*)malloc(sizeof(struct node));
n->value=a; // Assign value to node
n->repptr=newset; // Node's representative pointer
n->next=0;        // Initially no next node
newset->head=newset->tail=n; // Single element set
t->obj_node_ptr=n;    // Directory entry points to this node
t->key=a;
t->next=ndr;  // Insert at beginning of directory list
ndr=t;        // Update global directory pointer
}
struct rep* find(int x)
{
struct nodaddr*t=ndr;
// Traverse directory to find node with matching key
while(t!=0&&t->key!=x)
t=t->next;
return t->obj_node_ptr->repptr; // Return representative pointer
}
void unionset(int key1,int key2)
{
struct rep* set1,*set2;
struct node *t1;
set1=find(key1);
set2=find(key2);
if(set1==set2)
    printf("\n%d and %d belongs to same set\n",key1,key2);
else
{
// Update representative pointers for all nodes in set2
t1=set2->head;
while(t1!=0)
{
t1->repptr=set1;
t1=t1->next;
}
// Merge set2 into set1
set1->tail->next=set2->head;
set1->tail=set2->tail;
// Free old representative
free(set2);
}
}
//function to display a set
void display_set(int a)
{
struct rep* r;
struct node*t;
r= find(a);
t=r->head;
printf("set members containing%d:",a);
while(t!=0)
{
printf("%d,",t->value);
t=t->next;
}
}
//Demonstrates creation of sets, union operations, and find functionality.
void main()
{
 // Creating 5 disjoint sets: {10}, {20}, {30}, {40}, {50}
makeset(10);
makeset(20);
makeset(30);
makeset(40);
makeset(50);
// Display representatives before any unions
printf("find(10)=%X",find(10));
printf("\nfind(20)=%X",find(20));
printf("\nfind(30)=%X",find(30));
printf("\nfind(40)=%X",find(40));
// Perform union operations
unionset(10,20);
printf("\n after union of 10& 20 find(20)=%X",find(20));
unionset(30,40);
printf("\n after union of 30& 40 find(40)=%X",find(40));
unionset(20,40);
printf("\n after union of set containing 20 and set containing 40 find(40)=%X",find(40));
// Display final combined set
display_set(40);
}
