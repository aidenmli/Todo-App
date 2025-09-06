#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TASKS 100
#define MAX_LEN 100

typedef struct {
    char description[MAX_LEN];
    bool isDone;
} Task;

void addTask(Task tasks[], int *count);
void viewTasks(Task tasks[], int count);
void markDone(Task tasks[], int count);
void deleteTask(Task tasks[], int *count);

int main() {
    Task tasks[MAX_TASKS];
    int count = 0;
    int choice;

    while (1) {
        printf("\n--- TO-DO LIST ---\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Mark Task as Done\n");
        printf("4. Delete Task\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                addTask(tasks, &count);
                break;
            case 2:
                viewTasks(tasks, count);
                break;
            case 3:
                markDone(tasks, count);
                break;
            case 4:
                deleteTask(tasks, &count);
                break;
            case 5:
                printf("Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

void addTask(Task tasks[], int *count) {
    if (*count >= MAX_TASKS) {
        printf("Task list full!\n");
        return;
    }
    printf("Enter task description: ");
    fgets(tasks[*count].description, MAX_LEN, stdin);
    tasks[*count].description[strcspn(tasks[*count].description, "\n")] = 0; // remove newline
    tasks[*count].isDone = false;
    (*count)++;
    printf("Task added!\n");
}

void viewTasks(Task tasks[], int count) {
    if (count == 0) {
        printf("No tasks yet!\n");
        return;
    }
    printf("\nYour Tasks:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. [%c] %s\n", i + 1, tasks[i].isDone ? '✔' : ' ', tasks[i].description);
    }
}

void markDone(Task tasks[], int count) {
    int index;
    printf("Enter task number to mark done: ");
    scanf("%d", &index);
    getchar();
    if (index < 1 || index > count) {
        printf("Invalid task number.\n");
        return;
    }
    tasks[index - 1].isDone = true;
    printf("Task marked as done!\n");
}

void deleteTask(Task tasks[], int *count) {
    int index;
    printf("Enter task number to delete: ");
    scanf("%d", &index);
    getchar();
    if (index < 1 || index > *count) {
        printf("Invalid task number.\n");
        return;
    }
    for (int i = index - 1; i < *count - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    (*count)--;
    printf("Task deleted!\n");
}
