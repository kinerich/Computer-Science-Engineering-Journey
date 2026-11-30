#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

void insertBeginning(struct Node **head, int value) {
    if(head == NULL) return;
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
        return;
    }

    struct Node *tempsave = *head;
    *head = (*head)->next;

    free(tempsave);
}

void deleteLast(struct Node **head) {

    if(*head == NULL) {
        printf("List Empty\n");
        return;
    }

    
    struct Node *curr = *head;
    struct Node *prev = NULL;


    if((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return;
    }

   while(curr->next != NULL) {
       prev = curr;
        curr = curr->next;
   } 

   prev->next = NULL;
   free(curr);

}

void insertEnd(struct Node **head, int value) {
    if(*head == NULL) {
        return;
    }
    struct Node *curr = *head;


    while(curr->next != NULL) {
        curr = curr->next;
    }

    struct Node *newNode = malloc(sizeof(struct Node));
    if(newNode == NULL) {
        return;
    }
    newNode->data = value; 
    newNode->next = NULL;
    curr->next = newNode; 


};


void deleteValue(struct Node **head, int value) {
    struct Node *current = *head;
    struct Node *prev = NULL;


    while(current != NULL) {
        if(current->data == value) {
            if(prev == NULL) {
                *head = current->next;
            } else {
                prev->next = current->next; 
            }
            struct Node *temp = current;
            current = current->next;
            free(temp);
        } else {
            prev = current;
            current = current->next;
        }
    }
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
    deleteLast(&head);
    insertEnd(&head, 500);
    deleteValue(&head, 100);
    struct Node *current = head;
    while(current != NULL) {
        struct Node *temp = current;
        printf("data : %d\n", current->data);
        current = current->next;

        free(temp);
    }

}
