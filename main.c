#include <stdio.h>

#define MAX 100

int queue[MAX];
int front = -1, rear = -1;
int tokenNumber = 1;

/* ---------- CLEAR INPUT BUFFER ---------- */
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ---------- OPEN LOG FILE ---------- */
FILE* openLog() {
    return fopen("queue_details.txt", "a"); // append mode
}

/* ---------- CHECK IF QUEUE IS EMPTY ---------- */
int isEmpty() {
    return (front == -1);
}

/* ---------- CHECK IF QUEUE IS FULL ---------- */
int isFull() {
    return (rear == MAX - 1);
}

/* ---------- ADD TOKEN (ENQUEUE) ---------- */
void generateToken() {
    if (isFull()) {
        printf("\nQueue is Full! Cannot add more tokens.\n");

        FILE *log = openLog();
        fprintf(log, "Queue Full! Failed to add new token.\n");
        fclose(log);

        return;
    }

    if (front == -1)
        front = 0;

    queue[++rear] = tokenNumber++;

    printf("\nToken %d generated and added.\n", queue[rear]);

    FILE *log = openLog();
    fprintf(log, "Token %d generated and added to queue.\n", queue[rear]);
    fclose(log);
}

/* ---------- SERVE CUSTOMER (DEQUEUE) ---------- */
void serveCustomer() {
    if (isEmpty()) {
        printf("\nQueue is empty! No customers to serve.\n");

        FILE *log = openLog();
        fprintf(log, "Serve failed! Queue was empty.\n");
        fclose(log);

        return;
    }

    printf("\nServing Customer with Token: %d\n", queue[front]);

    FILE *log = openLog();
    fprintf(log, "Served customer with Token: %d\n", queue[front]);
    fclose(log);

    if (front == rear)
        front = rear = -1;
    else
        front++;
}

/* ---------- VIEW NEXT CUSTOMER ---------- */
void nextCustomer() {
    if (isEmpty()) {
        printf("\nNo customers waiting.\n");
    } else {
        printf("\nNext customer: Token %d\n", queue[front]);
    }
}

/* ---------- DISPLAY QUEUE ---------- */
void displayQueue() {
    if (isEmpty()) {
        printf("\nQueue is empty.\n");
        return;
    }

    printf("\nCustomers in Queue:\n");
    for (int i = front; i <= rear; i++) {
        printf("Token %d\n", queue[i]);
    }
}

/* ---------- COUNT CUSTOMERS ---------- */
void countCustomers() {
    if (isEmpty()) {
        printf("\nNo customers in queue.\n");
    } else {
        printf("\nTotal customers: %d\n", (rear - front + 1));
    }
}

/* ==================== MAIN FUNCTION ==================== */
int main() {
    int choice;

    // create or clear the file on start
    FILE *log = fopen("queue_details.txt", "w");
    fprintf(log, "==== Queue System Log Start ====\n");
    fclose(log);

    while (1) {
        printf("\n===== BANK TOKEN QUEUE SYSTEM =====\n");
        printf("1. Generate Token\n");
        printf("2. Serve Customer\n");
        printf("3. View Next Customer\n");
        printf("4. Display All Customers\n");
        printf("5. Count Customers\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Enter a NUMBER.\n");
            clearInput();
            continue;
        }

        switch (choice) {
            case 1: generateToken(); break;
            case 2: serveCustomer(); break;
            case 3: nextCustomer(); break;
            case 4: displayQueue(); break;
            case 5: countCustomers(); break;
            case 6:
                printf("\nExiting... Log saved in queue_details.txt\n");

                FILE *log = openLog();
                fprintf(log, "==== Queue System Closed ====\n");
                fclose(log);

                return 0;

            default: 
                printf("\nInvalid choice! Try again.\n");
        }
    }
}
