#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

//Declaring the structure of the msg,id and option will store the client id and choice respectively
struct mymsg {          
  long mtype;
  int sno;
  char mtext[200];
  int option;
};

int main(void){
  struct mymsg buf;
  int msgid, len;
  key_t key;

  //Using msgqfile and int 65 to create a unique key
  key = ftok("msgqfile", 65);               
  printf("The key is: %d\n", key);

  //Creating the message queue
  msgid = msgget(key, 0666 | IPC_CREAT);

while(1){
  int seqno;
  printf("Please enter your sequne no: \n");
  scanf("%d", &seqno);


  buf.sno = seqno;     
  buf.mtype = 69;

printf("Enter your choice: \n");

  int choice;
  scanf("%d",&choice);
  buf.option=choice;
  

printf("Enter your graph name: \n");
char gname[100];
scanf("%s",gname);
  strncpy(buf.mtext, gname, sizeof(buf.mtext) - 1);   //Copying the message to be sent to buf.mtext
      buf.mtype = 69;
      // buf.option = 1;    //Storing the choice for future use

      //Sending a message through the message queue
      if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
        perror("msgsnd");
        exit(1);
      }

      //Receiving a message through the message queue
      // if (msgrcv(msgid, &buf, sizeof(buf) - sizeof(long), seqno, 0) == -1) {
      //   perror("msgrcv");
      //   exit(1);
      // }
      // printf("Received message from the server is: %s\n", buf.mtext);     
      // printf("\n");
    } 
}






