#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

void insertBeginning(struct Node **head, int value) {
    struct Node *newNode = malloc(sizeof(struct Node));


    if(newNode == NULL) {
        perror("Allocation failed\n ");
        return;
    }

    (*newNode).data = value;
    newNode->next = *head;

    *head = newNode;

}

void deleteBeginning(struct Node **head) {
    if(*head == NULL) {
        printf("Cannot delete empty node");
    }

    struct Node *tempsave = *head;
    *head = (*head)->next;

    free(tempsave);


}
int main() {
    struct Node * head = malloc(sizeof(struct Node));

    if(head == NULL) {
        perror("Malloc -> failed\n");
        free(head);
        return 1;
    };


    struct Node * second = malloc(sizeof(struct Node));

    if(second == NULL) {
        perror("Memory allocation Failed");
        return 1;
    }

    (*head).data = 100;
    head->next = second;

    (*second).data = 200;
    second->next = NULL;


    insertBeginning(&head, 300);
    deleteBeginning(&head);

    struct Node *current = head;
    while(current != NULL) {
        struct Node *temp = current;
        printf("data : %d\n", current->data);
        current = current->next;

        free(temp);
    }

}
