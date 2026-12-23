/*
Concatenate two singly linked lists.

Traverses to the end of the first list and links its last node to the head
of the second list.

Time Complexity: O(n), where n is the number of nodes in the first list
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

node *concatenate(node *head1, node *head2)
{
    node *temp = head1;

    if (head1 == NULL)
    {
        printf("After concatenation:\n");
        return head2;
    }

    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = head2;
    printf("After concatenation:\n");
    return head1;
}

void display(node *head)
{
    node *temp = head;
    printf("List: ");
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
    node *head1 = NULL, *head2 = NULL, *tail = NULL, *new_node;
    int i, count1, count2, data;

    printf("Enter number of nodes for list 1: ");
    scanf("%d", &count1);
    for (i = 1; i <= count1; i++)
    {
        printf("Enter data for node %d: ", i);
        scanf("%d", &data);
        new_node = create_node(data);
        if (head1 == NULL)
        {
            head1 = new_node;
            tail = new_node;
        }
        else
        {
            tail->next = new_node;
            tail = new_node;
        }
    }

    tail = NULL;
    printf("Enter number of nodes for list 2: ");
    scanf("%d", &count2);
    for (i = 1; i <= count2; i++)
    {
        printf("Enter data for node %d: ", i);
        scanf("%d", &data);
        new_node = create_node(data);
        if (head2 == NULL)
        {
            head2 = new_node;
            tail = new_node;
        }
        else
        {
            tail->next = new_node;
            tail = new_node;
        }
    }

    head1 = concatenate(head1, head2);
    display(head1);
    free_list(head1);

    return 0;
}

/*
Sample Input:
2
1
2
2
3
4

Sample Output:
Enter number of nodes for list 1: Enter data for node 1: Enter data for node 2: Enter number of nodes for list 2: Enter data for node 1: Enter data for node 2: After concatenation:
List: 1->2->3->4->NULL
*/
