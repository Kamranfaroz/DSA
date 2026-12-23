/*
Find the largest and second largest elements in a singly linked list.

Scans the list once while keeping track of the two largest distinct values.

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

void find_second_largest(node *head)
{
    node *temp;
    int largest, second_largest;

    if (head == NULL || head->next == NULL)
    {
        printf("Not enough nodes\n");
        return;
    }

    if (head->data > head->next->data)
    {
        largest = head->data;
        second_largest = head->next->data;
    }
    else
    {
        largest = head->next->data;
        second_largest = head->data;
    }

    temp = head->next->next;
    while (temp != NULL)
    {
        if (temp->data > largest)
        {
            second_largest = largest;
            largest = temp->data;
        }
        else if (temp->data != largest &&
                 (second_largest == largest || temp->data > second_largest))
        {
            second_largest = temp->data;
        }
        temp = temp->next;
    }

    if (second_largest == largest)
    {
        printf("No second largest element, Max = %d\n", largest);
    }
    else
    {
        printf("Max = %d & Second Max = %d\n", largest, second_largest);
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
    find_second_largest(head);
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
Max = 35 & Second Max = 12
*/
