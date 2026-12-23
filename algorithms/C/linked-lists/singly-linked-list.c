/*
Singly Linked List implementation with basic operations.

Supports:
1. Insert at beginning
2. Insert at end
3. Insert at a given position (1-based)
4. Delete from beginning
5. Delete from end
6. Delete from a given position (1-based)
7. Search for an element
8. Display the list

Time Complexity:
- Insert/Delete at beginning: O(1)
- Insert/Delete at end: O(n)
- Insert/Delete at position: O(n)
- Search / Display: O(n)

Space Complexity: O(n)
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node *next;
} node;

node *create_node(int data)
{
    node *new_node = (node *)malloc(sizeof(node));
    if (new_node == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

node *insert_at_beginning(node *head, int data)
{
    node *new_node = create_node(data);
    new_node->next = head;
    head = new_node;
    printf("After insertion:\n");
    return head;
}

node *insert_at_end(node *head, int data)
{
    node *new_node = create_node(data);
    node *temp = head;

    if (head == NULL)
    {
        printf("After insertion:\n");
        return new_node;
    }

    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = new_node;
    printf("After insertion:\n");
    return head;
}

node *insert_at_position(node *head, int pos, int data)
{
    node *new_node, *temp;
    int i;

    if (pos < 1)
    {
        printf("Invalid position\n");
        return head;
    }

    if (pos == 1)
    {
        new_node = create_node(data);
        new_node->next = head;
        printf("After insertion:\n");
        return new_node;
    }

    temp = head;
    // Stop one node before the target position
    for (i = 1; i < pos - 1 && temp != NULL; i++)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Position out of range\n");
        return head;
    }

    new_node = create_node(data);
    new_node->next = temp->next;
    temp->next = new_node;
    printf("After insertion:\n");
    return head;
}

node *delete_at_beginning(node *head)
{
    node *temp = head;

    if (head == NULL)
    {
        printf("Underflow, list is empty\n");
        return NULL;
    }

    head = head->next;
    free(temp);
    printf("After deletion:\n");
    return head;
}

node *delete_at_end(node *head)
{
    node *temp = head, *to_delete;

    if (head == NULL)
    {
        printf("Underflow, list is empty\n");
        return NULL;
    }

    if (head->next == NULL)
    {
        free(head);
        printf("After deletion:\n");
        return NULL;
    }

    while (temp->next->next != NULL)
    {
        temp = temp->next;
    }
    to_delete = temp->next;
    temp->next = NULL;
    free(to_delete);
    printf("After deletion:\n");
    return head;
}

node *delete_at_position(node *head, int pos)
{
    node *temp, *to_delete;
    int i;

    if (head == NULL)
    {
        printf("Underflow, list is empty\n");
        return NULL;
    }

    if (pos < 1)
    {
        printf("Invalid position\n");
        return head;
    }

    if (pos == 1)
    {
        to_delete = head;
        head = head->next;
        free(to_delete);
        printf("After deletion:\n");
        return head;
    }

    temp = head;
    for (i = 1; i < pos - 1 && temp != NULL; i++)
    {
        temp = temp->next;
    }

    if (temp == NULL || temp->next == NULL)
    {
        printf("Invalid position\n");
        return head;
    }

    to_delete = temp->next;
    temp->next = to_delete->next;
    free(to_delete);
    printf("After deletion:\n");
    return head;
}

void search_element(node *head, int key)
{
    node *temp = head;
    int pos = 1;

    while (temp != NULL)
    {
        if (temp->data == key)
        {
            printf("Element found at position %d\n", pos);
            return;
        }
        temp = temp->next;
        pos++;
    }
    printf("Element not found\n");
}

void display(node *head)
{
    node *temp = head;
    while (temp != NULL)
    {
        printf("%d->", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void free_list(node *head)
{
    node *temp;
    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void)
{
    node *head = NULL;
    int choice, data, pos;

    while (1)
    {
        printf("\n--- Singly Linked List Menu ---\n");
        printf("1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert at position\n");
        printf("4. Delete from beginning\n");
        printf("5. Delete from end\n");
        printf("6. Delete from position\n");
        printf("7. Search element\n");
        printf("8. Display\n");
        printf("9. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            break;
        }

        switch (choice)
        {
        case 1:
            printf("Enter data: ");
            scanf("%d", &data);
            head = insert_at_beginning(head, data);
            display(head);
            break;
        case 2:
            printf("Enter data: ");
            scanf("%d", &data);
            head = insert_at_end(head, data);
            display(head);
            break;
        case 3:
            printf("Enter position and data: ");
            scanf("%d %d", &pos, &data);
            head = insert_at_position(head, pos, data);
            display(head);
            break;
        case 4:
            head = delete_at_beginning(head);
            display(head);
            break;
        case 5:
            head = delete_at_end(head);
            display(head);
            break;
        case 6:
            printf("Enter position: ");
            scanf("%d", &pos);
            head = delete_at_position(head, pos);
            display(head);
            break;
        case 7:
            printf("Enter element to search: ");
            scanf("%d", &data);
            search_element(head, data);
            break;
        case 8:
            display(head);
            break;
        case 9:
            free_list(head);
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }

    free_list(head);
    return 0;
}

/*
Sample Input:
1 10
2 20
3 2 15
7 15
6 2
9

Sample Output:
After insertion:
10->NULL
After insertion:
10->20->NULL
After insertion:
10->15->20->NULL
Element found at position 2
After deletion:
10->20->NULL
*/
