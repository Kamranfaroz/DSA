/*
Sort a singly linked list in ascending order.

Compares pairs of nodes and swaps their data values when they are out of order.

Time Complexity: O(n^2)
Space Complexity: O(1) auxiliary space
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

node *sort_list(node *head)
{
    node *i, *j;
    int temp_val;

    if (head == NULL || head->next == NULL)
    {
        printf("Not enough nodes to sort\n");
        return head;
    }

    for (i = head; i != NULL; i = i->next)
    {
        for (j = i->next; j != NULL; j = j->next)
        {
            if (i->data > j->data)
            {
                temp_val = i->data;
                i->data = j->data;
                j->data = temp_val;
            }
        }
    }

    return head;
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
    node *head = NULL, *tail = NULL, *new_node;
    int i, count, data;

    printf("Enter number of nodes: ");
    scanf("%d", &count);

    for (i = 1; i <= count; i++)
    {
        printf("Enter data for node %d: ", i);
        scanf("%d", &data);
        new_node = create_node(data);
        if (head == NULL)
        {
            head = new_node;
            tail = new_node;
        }
        else
        {
            tail->next = new_node;
            tail = new_node;
        }
    }

    printf("Original list: ");
    display(head);

    head = sort_list(head);
    printf("Sorted list: ");
    display(head);

    free_list(head);
    return 0;
}

/*
Sample Input:
4
30
10
40
20

Sample Output:
Enter number of nodes: Enter data for node 1: Enter data for node 2: Enter data for node 3: Enter data for node 4: Original list: 30->10->40->20->NULL
Sorted list: 10->20->30->40->NULL
*/
