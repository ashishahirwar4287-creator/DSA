#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

int isFull() {
    return (rear + 1) % MAX == front;
}

int isEmpty() {
    return front == -1;
}

void enqueue(int value) {
    if (isFull()) {
        printf("Queue Overflow! Cannot insert %d\n", value);
        return;
    }
    if (isEmpty()) {
        front = 0;
        rear = 0;
    } else {
        rear = (rear + 1) % MAX;  // Wrap around to index 0 when rear reaches MAX - 1
    }
    queue[rear] = value;
    printf("Enqueued: %d\n", value);
}

int dequeue() {
    if (isEmpty()) {
        printf("Queue Underflow! Queue is empty\n");
        return -1;
    }
    int removed = queue[front];

    if (front == rear) {
        front = rear = -1;        // Last element removed; reset to empty
    } else {
        front = (front + 1) % MAX; // Wrap around to index 0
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
    printf("Circular Queue (front -> rear): ");
    int i = front;
    while (1) {
        printf("%d ", queue[i]);
        if (i == rear) break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    enqueue(50);
    display();       // 10 20 30 40 50

    dequeue();       // Removes 10 (index 0 is now free)
    dequeue();       // Removes 20 (index 1 is now free)

    enqueue(60);     // Wraps around into index 0!
    enqueue(70);     // Wraps around into index 1!
    display();       // 30 40 50 60 70

    enqueue(80);     // Now genuinely full -> Overflow
    return 0;
}