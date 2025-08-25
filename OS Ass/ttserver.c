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
  // int x;
  // buf.mtype=x;

  msgid = msgget(key, 0666 | IPC_CREAT);

    while (1) {

   
    if (msgrcv(msgid, &buf, sizeof(buf) - sizeof(long), 69, 0) ==
        -1) {
      perror("msgrcv");
      exit(1);
    }
    // char text[200];
    // strncpy(text,buf.mtext,sizeof(text)-1);
     buf.mtype = buf.id;

    int pipe1[2];
    int pipe2[2];

    if(pipe(pipe1) == -1 ||  pipe(pipe2)==-1){
      perror("Pipe creation failed\n"); //also prints the error, special print function
      return -1;
   }


//option handling
   if(buf.option==1){
        pid_t p=fork();

         if(p == -1){ 
      perror("Error in forking\n");
    }
        
        else if(p==0){ //child process
                   printf("Received message: %s\n", buf.mtext);
    strncpy(buf.mtext, "Hello", sizeof(buf.mtext) - 1);
        buf.mtype = buf.id;
    if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
      perror("msgsnd");
      exit(1);
    }
        }


    else{
        wait(NULL);
    }
   } //end of option 1
   else if(buf.option==2){
                    printf("Received message: %s\n", buf.mtext);
    strcpy(buf.mtext, "yes");
        buf.mtype = buf.id;
    if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
      perror("msgsnd");
      exit(1);
    }


   }








  }//end of while(listening)

  if(msgctl(msgid, IPC_RMID, NULL) == -1){
        perror("Error in msgctl in line 52\n");
        exit(-4);
     }
   
}
