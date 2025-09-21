#include <stdio.h>
#define MAX 5

// Queue 1
int queue1[MAX];
int front1 = -1, rear1 = -1;

// Queue 2
int queue2[MAX];
int front2 = -1, rear2 = -1;

// VIP Queue
int VIPqueue[MAX];
int VIPfront = -1, VIPrear = -1;

// ---------- Enqueue Function ----------
void enqueue(int queue[], int *front, int *rear, int customerID) {
    if (*rear == MAX - 1) {
        printf("Queue is full! Cannot add more customers.\n");
        return;
    }
    if (*front == -1) *front = 0;
    (*rear)++;
    queue[*rear] = customerID;
    printf("Customer %d added to the queue.\n", customerID);
}

// ---------- Dequeue Function ----------
void dequeue(int queue[], int *front, int *rear) {
    if (*front == -1 || *front > *rear) {
        printf("Queue is empty! No customers to serve.\n");
        return;
    }
    printf("Customer %d has been served.\n", queue[*front]);
    (*front)++;
}

// ---------- Display Function ----------
void display(int queue[], int front, int rear) {
    if (front == -1 || front > rear) {
        printf("Queue is empty!\n");
        return;
    }
    printf("Current Queue: ");
    for (int i = front; i <= rear; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");
}

// ---------- Main ----------
int main() {
    int choice, customerID, queueChoice, VIPpass;

    while (1) {
        printf("\n--- Customer Service System ---\n");
        printf("1. Add Customer\n");
        printf("2. Serve Next Customer (VIP served first automatically)\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Choose Queue: (1 = Counter 1, 2 = Counter 2, 3 = VIP Queue): ");
                scanf("%d", &queueChoice);

                printf("Enter Customer ID: ");
                scanf("%d", &customerID);

                if (queueChoice == 1)
                    enqueue(queue1, &front1, &rear1, customerID);
                else if (queueChoice == 2)
                    enqueue(queue2, &front2, &rear2, customerID);
                else if (queueChoice == 3) {
                    printf("Enter VIP Pass (1 = Yes, 0 = No): ");
                    scanf("%d", &VIPpass);
                    if (VIPpass == 1)
                        enqueue(VIPqueue, &VIPfront, &VIPrear, customerID);
                    else
                        printf("Access Denied! Customer %d not added to VIP queue.\n", customerID);
                }
                else
                    printf("Invalid queue choice!\n");
                break;

            case 2:
                // Serve automatically with VIP priority
                if (VIPfront != -1 && VIPfront <= VIPrear) {
                    dequeue(VIPqueue, &VIPfront, &VIPrear);
                }
                else if (front1 != -1 && front1 <= rear1) {
                    dequeue(queue1, &front1, &rear1);
                }
                else if (front2 != -1 && front2 <= rear2) {
                    dequeue(queue2, &front2, &rear2);
                }
                else {
                    printf("All queues are empty! No customers to serve.\n");
                }
                break;

            case 3:
                printf("Display which Queue? (1 = Counter 1, 2 = Counter 2, 3 = VIP Queue): ");
                scanf("%d", &queueChoice);

                if (queueChoice == 1)
                    display(queue1, front1, rear1);
                else if (queueChoice == 2)
                    display(queue2, front2, rear2);
                else if (queueChoice == 3)
                    display(VIPqueue, VIPfront, VIPrear);
                else
                    printf("Invalid queue choice!\n");
                break;

            case 4:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
