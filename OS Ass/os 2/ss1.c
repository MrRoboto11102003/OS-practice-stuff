#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

struct mymsg2{
  long mtype;
  char mtext[200];
};


bool visited[MAX_NODES];
pthread_t threads[MAX_NODES];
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
            pthread_create(&threads[thread_count], NULL, BFS, newNode);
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

int main(void){
struct mymsg2 com;
  int msgid2,len2;
  key_t key2;
  int status2;

  key2 = ftok(
      "msgqfile",
      20); // using msgqfile and 20 to create a unique key for out message queue

      printf("The key2 is: %d\n", key2);
         msgid2 = msgget(key2, 0666 | IPC_CREAT);
while(1){
          if (msgrcv(msgid2, &com, sizeof(com) - sizeof(long), 26, 0) == -1) {
      // perror("msgrcv");
      exit(1);
    }
    printf("%s",com.mtext);
}
}