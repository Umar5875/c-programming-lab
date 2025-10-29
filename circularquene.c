#include <stdio.h>
#include <stdlib.h>
#define size 10
int que[size], front = 0, rear = 0;
void enque(int data);
int deque();
void display();
int search(int item);
void main() {
int opt, item, ans;
while (1) {
printf("1.insert\n2.delete\n3.display\n4.search\n5.exit\n");
printf("Your option: ");
scanf("%d", &opt);
switch (opt) {
 case 1:
 printf("Item to insert: ");
 scanf("%d", &item);
 enque(item);
 break;
case 2:
item = deque();
printf("Deleted item = %d\n", item);
break;
case 3:
display();
break;
case 4:
printf("Item to search: ");
scanf("%d", &item);
ans = search(item);
if (ans == 1)
printf("Found..\n");
else
printf("Not found..\n");
break;
case 5:
exit(0);
 }
}
}
// Function to insert
void enque(int data) {
int r1 = (rear + 1) % size;
if (r1 == front)
printf("Queue is full\n");
else {
rear = r1;
que[rear] = data;
    }
}
// Function to delete
int deque() {
    if (front == rear) {
        printf("Queue is empty\n");
        exit(1);
    } else {
        front = (front + 1) % size;
        return que[front];
    }
}
// Function to display queue
void display() {
    int f = front, r = rear;
    while (f != r) {
        f = (f + 1) % size;
        printf("%d\n", que[f]);
    }
    return;
}
// Function to search
int search(int item) {
    int f = front, r = rear;
    while (f != r) {
        f = (f + 1) % size;
        if (que[f] == item)
            return 1;
    }
    return 0;
}
