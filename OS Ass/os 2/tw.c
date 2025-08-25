// This is the main server which caters to our requests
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
  int sno;
  char mtext[200];
  int option;
}; 

struct mymsg2{
  long mtype;
  char mtext[200];
};





   int main(void){
  struct mymsg buf;
  int msgid, len;
  key_t key;
  int status;

  struct mymsg2 com;
  int msgid2,len2;
  key_t key2;
  int status2;

  key = ftok(
      "msgqfile",
      65); // using msgqfile and 65 to create a unique key for out message queue
  // printf("The key is: %d\n", key);

    key2 = ftok(
      "msgqfile",
      20); // using msgqfile and 20 to create a unique key for out message queue
  
  printf("The key1 is: %d\n", key);
    printf("The key2 is: %d\n", key2);

  msgid = msgget(key, 0666 | IPC_CREAT);
  msgid2 = msgget(key2, 0666 | IPC_CREAT);
while(1){
  if (msgrcv(msgid, &buf, sizeof(buf) - sizeof(long), 69, 0) == -1) {
      // perror("msgrcv");
      exit(1);
    }
     
     if(buf.option==1 || buf.option==2){
      printf("send to primary server \n");
      com.mtype=25;
      strcpy(com.mtext,"Sending message to ps\n");
       if (msgsnd(msgid2, &com, sizeof(com) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }
     }
     else{
      if(buf.option==3){
          if(buf.sno%2==0){
            printf("send to second server 2\n");
            com.mtype=27;
      strcpy(com.mtext,"Sending message to ss2\n");
       if (msgsnd(msgid2, &com, sizeof(com) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }
          }
          else{
            printf("send to secondary server 1 \n");
            com.mtype=26;
      strcpy(com.mtext,"Sending messageto ss1 \n");
       if (msgsnd(msgid2, &com, sizeof(com) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }
          }
      }
      else{
          if(buf.sno%2==0){
            printf("send to second server 2 \n");
            com.mtype=27;
      strcpy(com.mtext,"Sending messageto ss2 \n");
       if (msgsnd(msgid2, &com, sizeof(com) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }
          }
          else{
            printf("send to secondary server 1 \n");
            com.mtype=26;
      strcpy(com.mtext,"Sending message  to ss1 \n");
       if (msgsnd(msgid2, &com, sizeof(com) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }
          }
      }
     }
}
   }