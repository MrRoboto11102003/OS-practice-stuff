#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct mymsg {
   long mtype;
   char mtext[200];
};

int main(void){
    struct mymsg buf;
int msgid,len;
key_t key;

key=ftok("testfile",69);
printf("The key is: %d\n", key);

msgid=msgget(key, 0666 | IPC_CREAT);


int cid;
printf("Please enter your client ID: \n");
scanf("%d",&cid);

buf.mtype=cid;

while(1){
    printf("Enter 1 to contact the Ping server\n");
    printf("Enter 2 to contact the File Search server\n");
    printf("Enter 3 to contact the File word count server\n");
    printf("Enter 4 if the client wishes to exit\n");
    int choice;
    scanf("%d",&choice);
    if(choice==1){
        //code to execute the first statement
         strncpy(buf.mtext, "HI", sizeof(buf.mtext) - 1);
         if(msgsnd(msgid,&buf,sizeof(buf.mtext),0)==-1){
            perror("msgsnd");
            exit(1);
         }
         if (msgrcv(msgid, &buf, sizeof(buf.mtext), 1, 0) == -1) {
        perror("msgrcv");
        exit(1);
    }
     printf("Received message from the other side is: %s\n",buf.mtext);
     printf("\n");

    }
    else if(choice==2){
        //code to execute the second statement
    }
    else if(choice==3){
        //code to execute third statement
    }
    else if(choice==4){
        //code for forth
        break;
    }
    else{
        printf("Please enter a valid number");
    }
}


}