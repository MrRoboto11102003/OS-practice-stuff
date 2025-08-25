#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct mymsg{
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

printf("THe msgid is %d\n",msgid);

printf("Please start writing mate\n");

buf.mtype=1;

while(1){
    if(fgets(buf.mtext, sizeof(buf.mtext), stdin) == NULL) break;
    len=strlen(buf.mtext);
      if(buf.mtext[len - 1] == '\n'){
           buf.mtext[len - 1] = '\0';
      }
msgsnd(msgid,&buf,len+1,0);

}
msgctl(msgid, IPC_RMID, NULL);

return;
}