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
// int x;
// buf.mtype=x;

msgid=msgget(key, 0666 | IPC_CREAT);
while(1){
if (msgrcv(msgid, &buf, sizeof(buf.mtext), buf.mtype, 0) == -1) {//figure out how to replace 1 with the cid
        perror("msgrcv");
        exit(1);
    }
     printf("Received message: %s\n",buf.mtext);
     buf.mtype=1;
strncpy(buf.mtext, "Hello", sizeof(buf.mtext) - 1);
         if(msgsnd(msgid,&buf,sizeof(buf.mtext),0)==-1){
            perror("msgsnd");
            exit(1);
         }
         
}

}