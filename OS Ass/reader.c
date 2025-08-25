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

printf("Reader is ready to read\n");
while(1){
     if(msgrcv(msgid, &buf, sizeof(buf.mtext), 0, 0) == -1){
         perror("Error in msgrcv in line 43\n");
         exit(1);
      }
// msgrcv(msgid, &buf, sizeof(buf.mtext), 0, 0);
      printf("Reader: %s\n", buf.mtext); 
}

return 0;
}