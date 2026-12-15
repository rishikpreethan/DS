#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;

// Helper to allocate a new node
struct Node* createNode(int data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Insert at beginning
void insertBeginning(int data) {
    struct Node *newNode = createNode(data);
    if (newNode == NULL) return;

    if (head != NULL) {
        newNode->next = head;
        head->prev = newNode;
    }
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
    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->prev = temp;
}

// Insert at specific position (1-based)
void insertPos(int data, int pos) {
    if (pos < 1) {
        printf("Invalid Position\n");
        return;
    }

    if (pos == 1) {
        insertBeginning(data);
        return;
    }

    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Invalid Position\n");
        return;
    }

    struct Node *newNode = createNode(data);
    if (newNode == NULL) return;

    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next != NULL) {
        temp->next->prev = newNode;
    }

    temp->next = newNode;
}

// Delete from beginning
void deleteBeginning() {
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

    head = head->next;
    head->prev = NULL;

    free(temp);
}

// Delete from end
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

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->prev->next = NULL;

    free(temp);
}

// Delete at specific position (1-based)
void deletePos(int pos) {
    if (head == NULL) {
        printf("List is Empty\n");
        return;
    }

    if (pos < 1) {
        printf("Invalid Position\n");
        return;
    }

    struct Node *del_node = head;

    for (int i = 1; i < pos && del_node != NULL; i++) {
        del_node = del_node->next;
    }

    if (del_node == NULL) {
        printf("Invalid Position\n");
        return;
    }

    if (del_node == head) {
        head = del_node->next;
    }

    if (del_node->next != NULL) {
        del_node->next->prev = del_node->prev;
    }

    if (del_node->prev != NULL) {
        del_node->prev->next = del_node->next;
    }

    if (head != NULL) {
        head->prev = NULL;
    }

    free(del_node);
}

// Display list forward
void display() {
    if (head == NULL) {
        printf("List is Empty\n");
        return;
    }

    struct Node *temp = head;
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    insertBeginning(20);
    insertBeginning(10);
    insertEnd(30);
    insertEnd(40);
    insertPos(25, 3);     // List: 10 <-> 20 <-> 25 <-> 30 <-> 40 <-> NULL
    display();

    deleteBeginning();    // List: 20 <-> 25 <-> 30 <-> 40 <-> NULL
    deleteEnd();          // List: 20 <-> 25 <-> 30 <-> NULL
    deletePos(2);         // List: 20 <-> 30 <-> NULL
    display();

    return 0;
}
