#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

// Helper to allocate a new node
struct Node* createNode(int data) {
    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Insert at beginning
void insertBegin(int data) {
    struct Node *newNode = createNode(data);
    if (newNode == NULL) return;

    newNode->next = head;
    head = newNode;
}

// Insert at end
void insertEnd(int data) {
    struct Node *newNode = createNode(data);
    if (newNode == NULL) return;

    if (head == NULL) {
        head = newNode;
        return;
    }

    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

// Insert at specific position (1-based)
void insertPos(int data, int pos) {
    if (pos < 1) {
        printf("Invalid Position\n");
        return;
    }

    if (pos == 1) {
        insertBegin(data);
        return;
    }

    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL) {
        printf("Invalid Position\n");
        return;
    }

    struct Node *newNode = createNode(data);
    if (newNode == NULL) return;

    newNode->next = temp->next;
    temp->next = newNode;
}

// Delete at beginning
void deleteBegin() {
    if (head == NULL) {
        printf("List is Empty\n");
        return;
    }

    struct Node *temp = head;
    head = head->next;
    free(temp);
}

// Delete at end
void deleteEnd() {
    if (head == NULL) {
        printf("List is Empty\n");
        return;
    }

    struct Node *temp = head;

    if (head->next == NULL) {
        head = NULL;
        free(temp);
        return;
    }

    while (temp->next->next != NULL)
        temp = temp->next;

    free(temp->next);
    temp->next = NULL;
}

// Delete at specific position (1-based)
void deletePos(int pos) {
    if (head == NULL) {
        printf("List is Empty\n");
        return;
    }

    struct Node *temp = head;

    if (pos == 1) {
        head = head->next;
        free(temp);
        return;
    }

    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL || temp->next == NULL) {
        printf("Invalid Position\n");
        return;
    }

    struct Node *del = temp->next;
    temp->next = del->next;
    free(del);
}

// Display list
void display() {
    struct Node *temp = head;

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    insertEnd(10);
    insertEnd(20);
    insertEnd(30);       // 10 -> 20 -> 30 -> NULL
    insertBegin(5);      // 5 -> 10 -> 20 -> 30 -> NULL
    insertPos(15, 3);    // 5 -> 10 -> 15 -> 20 -> 30 -> NULL
    display();

    deleteBegin();       // 10 -> 15 -> 20 -> 30 -> NULL
    deleteEnd();         // 10 -> 15 -> 20 -> NULL
    deletePos(2);        // 10 -> 20 -> NULL
    display();

    return 0;
}
