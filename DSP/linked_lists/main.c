#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct Node {
    int data;
    struct Node *next;
}Node;

Node* createNode(int data) {
    // Create new node with the given data
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode -> data = data;
    newNode -> next = NULL;

    return newNode;
}

Node* insertNodeLast(Node* head, int data) {
    Node* nextNode = createNode(data);
    if(head == NULL) {        
        return nextNode;
    }
    Node* current = head;
    while(current -> next != NULL) {
        current = current -> next;
    }
    current -> next = nextNode;
    return head;
}

Node* insertNodeFirst(Node* head, int data) {
    Node* newNode = createNode(data);
    newNode -> next = head;
    //head = newNode;
    return newNode;
}

void printList(Node* head) {
    while(head != NULL) {
        printf("%d -> ", head -> data);
        head = head -> next;
    }
    printf("NULL\n");
}

bool findNode(Node* head, int data) {
    while(head != NULL) {
        if(head -> data == data) {
            return true;
        }
        head = head -> next;
    }
    return false;
}

void deleteNode(Node* head, int data) {
    Node* current = head;
    Node* previous = NULL;

    // If head node itself holds the key to be deleted
    if(current != NULL && current -> data == data) {
        head = current -> next; // Changed head
        free(current);         // Free old head
        return;
    }

    // Search for the key to be deleted, keep track of the previous node
    while(current != NULL && current -> data != data) {
        previous = current;
        current = current -> next;
    }

    // If key was not present in linked list
    if(current == NULL) return;

    // Unlink the node from linked list
    previous -> next = current -> next;
    free(current); // Free memory
}

Node* reverseList(Node* head) {
    Node* previous = NULL;
    Node* current = head;
    Node* next = NULL;

    while(current != NULL) {
        next = current -> next; // Store next node
        current -> next = previous; // Reverse current node's pointer
        previous = current; // Move pointers one position ahead
        current = next;
    }
    return previous;
}

int main(int argc, char *argv[]) {
    printf("Hello World\n");

    // Create head node pointer variable
    Node* head = NULL;

    // Create new node with data and point root to new node
    //head = createNode(10);
    //printf("%d", head->data);

    int ids[] = {10, 20, 30};
    for(int i=0; i<3; i++) {
        head = insertNodeLast(head, ids[i]);
    }
    printList(head);

    head = NULL;
    for(int i=0; i<3; i++) {
        head = insertNodeFirst(head, ids[i]);
    }
    printList(head);

    int searchId = 20;
    if(findNode(head, searchId)) {
        printf("Node with data %d found in the list\n", searchId);
        deleteNode(head, searchId);
        printList(head);
    } else {
        printf("Node with data %d not found in the list\n", searchId);
    }

    printf("Reversing the list\n");
    head = reverseList(head);
    printList(head);

    return 0;
}