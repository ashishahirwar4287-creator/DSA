#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

int isFull() {
    return rear == MAX - 1;
}

int isEmpty() {
    return front == -1 || front > rear;
}

void enqueue(int value) {
    if (isFull()) {
        printf("Queue Overflow! Cannot insert %d\n", value);
        return;
    }
    if (front == -1) {
        front = 0;  // First element inserted
    }
    rear++;
    queue[rear] = value;
    printf("Enqueued: %d\n", value);
}

int dequeue() {
    if (isEmpty()) {
        printf("Queue Underflow! Queue is empty\n");
        return -1;
    }
    int removed = queue[front];
    front++;

    // Reset pointers if queue becomes empty after deletion
    if (front > rear) {
        front = rear = -1;
    }
    printf("Dequeued: %d\n", removed);
    return removed;
}

int peek() {
    if (isEmpty()) {
        printf("Queue is empty\n");
        return -1;
    }
    return queue[front];
}

void display() {
    if (isEmpty()) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front -> rear): ");
    for (int i = front; i <= rear; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    display();            // 10 20 30

    printf("Front element: %d\n", peek());  // 10
    dequeue();            // Removes 10
    display();            // 20 30

    enqueue(40);
    enqueue(50);
    enqueue(60);          // Overflow because rear reached MAX - 1
    display();            // 20 30 40 50

    return 0;
}