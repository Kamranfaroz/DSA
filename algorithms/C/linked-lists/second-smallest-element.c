/*
Find the smallest and second smallest elements in a singly linked list.

Scans the list once while keeping track of the two smallest distinct values.

Time Complexity: O(n)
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

void find_second_smallest(node *head)
{
    node *temp;
    int smallest, second_smallest;

    if (head == NULL || head->next == NULL)
    {
        printf("Not enough nodes\n");
        return;
    }

    if (head->data < head->next->data)
    {
        smallest = head->data;
        second_smallest = head->next->data;
    }
    else
    {
        smallest = head->next->data;
        second_smallest = head->data;
    }

    temp = head->next->next;
    while (temp != NULL)
    {
        if (temp->data < smallest)
        {
            second_smallest = smallest;
            smallest = temp->data;
        }
        else if (temp->data != smallest &&
                 (second_smallest == smallest || temp->data < second_smallest))
        {
            second_smallest = temp->data;
        }
        temp = temp->next;
    }

    if (second_smallest == smallest)
    {
        printf("No second smallest element, Min = %d\n", smallest);
    }
    else
    {
        printf("Min = %d & Second Min = %d\n", smallest, second_smallest);
    }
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
    int count, i, data;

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

    display(head);
    find_second_smallest(head);
    free_list(head);

    return 0;
}

/*
Sample Input:
4
12
35
1
10

Sample Output:
Enter number of nodes: Enter data for node 1: Enter data for node 2: Enter data for node 3: Enter data for node 4: 12->35->1->10->NULL
Min = 1 & Second Min = 10
*/
