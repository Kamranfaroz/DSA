/*
Linear Queue implementation using an array.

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

#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

// Insert an element at the rear of the queue
void enqueue(int value)
{
    if (rear == MAX - 1)
    {
        printf("Overflow, can't enqueue\n");
    }
    else if (front == -1 && rear == -1)
    {
        front = rear = 0;
        queue[rear] = value;
    }
    else
    {
        rear++;
        queue[rear] = value;
    }
}

// Remove an element from the front of the queue
void dequeue(void)
{
    if (front == -1 && rear == -1)
    {
        printf("Underflow, can't dequeue\n");
    }
    else if (front == rear)
    {
        printf("Dequeued: %d\n", queue[front]);
        front = rear = -1;
    }
    else
    {
        printf("Dequeued: %d\n", queue[front]);
        front++;
    }
}

// Show the front element without removing it
void peek(void)
{
    if (front == -1 && rear == -1)
    {
        printf("Underflow, can't peek\n");
    }
    else
    {
        printf("Front: %d\n", queue[front]);
    }
}

// Print all elements currently in the queue
void display(void)
{
    int i;
    if (front == -1 && rear == -1)
    {
        printf("Underflow, can't display\n");
    }
    else
    {
        printf("Queue: ");
        for (i = front; i <= rear; i++)
        {
            printf("%d ", queue[i]);
        }
        printf("\n");
    }
}

int main(void)
{
    int i, count, num;

    printf("Enter number of elements to enter (Max = %d): ", MAX);
    scanf("%d", &count);

    for (i = 0; i < count; i++)
    {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &num);
        enqueue(num);
    }

    display();
    dequeue();
    peek();

    return 0;
}

/*
Sample Input:
3
10
20
30

Sample Output:
Enter number of elements to enter (Max = 5): Enter element 1: Enter element 2: Enter element 3: Queue: 10 20 30
Dequeued: 10
Front: 20
*/
