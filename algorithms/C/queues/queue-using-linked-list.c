/*
Linear Queue implementation using a linked list.

Supports:
1. Enqueue (insert at rear)
2. Dequeue (remove from front)
3. Peek (view front element)
4. Display (print queue elements)

Time Complexity:
- Enqueue: O(1)
- Dequeue: O(1)
- Peek: O(1)
- Display: O(n)

Space Complexity: O(n)
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node *next;
} node;

node *front = NULL;
node *rear = NULL;

// Create a new queue node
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

// Insert an element at the rear of the queue
void enqueue(int value)
{
    node *new_node = create_node(value);
    if (front == NULL && rear == NULL)
    {
        front = rear = new_node;
    }
    else
    {
        rear->next = new_node;
        rear = new_node;
    }
}

// Remove an element from the front of the queue
void dequeue(void)
{
    if (front == NULL && rear == NULL)
    {
        printf("Underflow, can't dequeue\n");
    }
    else
    {
        node *temp = front;
        printf("Deleted: %d\n", front->data);
        front = front->next;
        if (front == NULL)
        {
            rear = NULL;
        }
        free(temp);
    }
}

// Show the front element without removing it
void peek(void)
{
    if (front == NULL && rear == NULL)
    {
        printf("Empty queue, can't peek\n");
    }
    else
    {
        printf("Front: %d\n", front->data);
    }
}

// Print all elements in the queue
void display(void)
{
    if (front == NULL && rear == NULL)
    {
        printf("Empty queue, can't print\n");
    }
    else
    {
        node *temp = front;
        printf("Queue: ");
        while (temp != NULL)
        {
            printf("%d ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }
}

// Free any remaining nodes before exit
void free_queue(void)
{
    node *temp;
    while (front != NULL)
    {
        temp = front;
        front = front->next;
        free(temp);
    }
    rear = NULL;
}

int main(void)
{
    int i, count, num;

    printf("Enter number of elements to enter: ");
    scanf("%d", &count);

    for (i = 0; i < count; i++)
    {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &num);
        enqueue(num);
    }

    peek();
    dequeue();
    display();
    free_queue();

    return 0;
}

/*
Sample Input:
3
10
20
30

Sample Output:
Enter number of elements to enter: Enter element 1: Enter element 2: Enter element 3: Front: 10
Deleted: 10
Queue: 20 30
*/
