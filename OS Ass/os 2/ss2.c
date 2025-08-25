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
          if (msgrcv(msgid2, &com, sizeof(com) - sizeof(long), 27, 0) == -1) {
      // perror("msgrcv");
      exit(1);
    }
    printf("%s",com.mtext);
}
}