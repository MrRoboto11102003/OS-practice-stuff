#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

struct mymsg {
  long mtype;
  int id;
  char mtext[200];
  int option;
};

int main(void) {
  struct mymsg buf;
  int msgid, len;
  key_t key;

  key = ftok("msgqfile", 65);
  printf("The key is: %d\n", key);

  msgid = msgget(key, 0666 | IPC_CREAT);

  int cid;
  printf("Please enter your client ID: \n");
  scanf("%d", &cid);

  buf.id = cid;
  buf.mtype = 69;

  while (1) {
    printf("Enter 1 to contact the Ping server\n");
    printf("Enter 2 to contact the File Search server\n");
    printf("Enter 3 to contact the File word count server\n");
    printf("Enter 4 if the client wishes to exit\n");
    int choice;
    scanf("%d", &choice);
    if (choice == 1) {
      // code to execute the first statement
      strncpy(buf.mtext, "HI", sizeof(buf.mtext) - 1);
      buf.mtype = 69;
      buf.option = choice;
      if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }
      // printf("Sent Message ");
      if (msgrcv(msgid, &buf, sizeof(buf) - sizeof(long), cid, 0) == -1) {
        perror("msgrcv");
        exit(1);
      }
      printf("Received message from the other side is: %s\n", buf.mtext);
      printf("\n");

    } else if (choice == 2) {
      buf.mtype = 69;
      buf.option = choice;
      printf("please enter your file name:");
      char str[200];
      scanf("%s", str);
      printf("executed");
      strcpy(buf.mtext, str);
      if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }
      if (msgrcv(msgid, &buf, sizeof(buf) - sizeof(long), cid, 0) == -1) {
        perror("msgrcv");
        exit(1);
      }
      printf("Received message from the other side is: %s\n", buf.mtext);
      printf("\n");

      // code to execute the second statement
    } else if (choice == 3) {
      buf.mtype = 69;
      buf.option = choice;
      printf("please enter your file name:");
      char str[200];
      scanf("%s", str);
      printf("executed");
      strcpy(buf.mtext, str);
      if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }
      if (msgrcv(msgid, &buf, sizeof(buf) - sizeof(long), cid, 0) == -1) {
        perror("msgrcv");
        exit(1);
      }
      printf("Received message from the other side is: %s\n", buf.mtext);
      printf("\n");
    } else if (choice == 4) {
      //   if(msgctl(msgid, IPC_RMID, NULL) == -1){
      //     perror("Error in msgctl in line 52\n");
      //     exit(-4);
      //  }
      exit(1);
      break;
    } else {
      printf("Please enter a valid number");
    }
  }
}