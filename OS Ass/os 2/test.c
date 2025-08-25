
#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_NODES 100
#define MAX_QUEUE_SIZE 100

// Global variables
bool visited[MAX_NODES];
pthread_t threads[MAX_NODES];
int thread_count = 0;
char message_queue[MAX_QUEUE_SIZE][MAX_NODES];
int queue_size = 0;

// Function to be executed by the thread for DFS
void* DFS(int node, int adjMatrix[MAX_NODES][MAX_NODES]) {
    bool isTerminalNode = true;

    // Checking if the node is terminal or not
    for (int i = 0; i < MAX_NODES; i++) {
        if (!visited[i] && adjMatrix[node][i] == 1) {
            isTerminalNode = false;
            break;
        }
    }

    if (isTerminalNode) {
        // Add the node name to the message queue
    } else {
        // Wait for all child threads to finish
        for (int i = 0; i < thread_count; i++) {
            pthread_join(threads[i], NULL);
        }
    }

    // Create new threads for unvisited nodes
    for (int i = 0; i < MAX_NODES; i++) {
        if (!visited[i] && adjMatrix[node][i] == 1) {
            int* newNode = malloc(sizeof(int));
            *newNode = i;
            pthread_create(&threads[thread_count], NULL, DFS, newNode);
            thread_count++;
        }
    }

    // Exit the thread
    pthread_exit(NULL);
}

// Function to be executed by the thread for BFS
void* BFS(int node, int adjMatrix[MAX_NODES][MAX_NODES]) {
    // Create a queue for BFS
    int queue[MAX_NODES];
    int front = 0;
    int rear = 0;

    // Enqueue the starting node
    queue[rear++] = node;
    visited[node] = true;

    // Create new threads for unvisited nodes
    for (int i = 0; i < MAX_NODES; i++) {
        if (!visited[i] && adjMatrix[node][i] == 1) {
            int* newNode = malloc(sizeof(int));
            *newNode = i;
            pthread_create(&threads[thread_count], NULL, DFS, newNode);
            thread_count++;
        }
    }

    // Wait for all child threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }
    //send message to queue here

    while (front < rear) {
        // Dequeue a node from the queue
        int currentNode = queue[front++];
        // Add the node name to the message queue

        // Visit all adjacent nodes of the dequeued node
        for (int i = 0; i < MAX_NODES; i++) {
            if (!visited[i] && adjMatrix[currentNode][i] == 1) {
                // Enqueue the adjacent node
                queue[rear++] = i;
                visited[i] = true;
            }
        }
    }

    // Exit the thread
    pthread_exit(NULL);
}


int main() {
    // Initialize the adjacency matrix
    int adjMatrix[MAX_NODES][MAX_NODES] = {
        // ... (initialize the adjacency matrix)
    };

    // Initialize the visited array
    for (int i = 0; i < MAX_NODES; i++) {
        visited[i] = false;
    }

    // Create a new thread for the starting node
    int startingNode = 0; // Change this to the desired starting node
    int* newNode = malloc(sizeof(int));
    *newNode = startingNode;
    pthread_create(&threads[thread_count], NULL, DFS, newNode);
    thread_count++;

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the messages in the message queue
    for (int i = 0; i < queue_size; i++) {
        printf("%s\n", message_queue[i]);
    }

    return 0;
}
    