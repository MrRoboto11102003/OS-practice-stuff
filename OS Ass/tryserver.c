//This is the main server which caters to our requests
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
};                        //we use id to store the client id so that the correct output goes to the correct client  and option to see which option the user selects

int main(void) {
  struct mymsg buf;
  int msgid, len;
  key_t key;
  int status;

  key = ftok("msgqfile", 65);       //using msgqfile and 65 to create a unique key for out message queue
  printf("The key is: %d\n", key);
  

  msgid = msgget(key, 0666 | IPC_CREAT);

  while (1) {                                 //runnning an infinite loop to keep on listening to the demands

    if (msgrcv(msgid, &buf, sizeof(buf) - sizeof(long), 69, 0) == -1) {
      perror("msgrcv");
      exit(1);
    }
    
    buf.mtype = buf.id;                       //storing the mtype as the id so that the output is sent to the correct user

    int pipe1[2];                                 //creating a pipe in case their is communication between the main server and its children in any case
   
   
    if (pipe(pipe1) == -1 ) {
      perror("Pipe creation failed\n"); 
      return -1;
    }

    // option handling
    if (buf.option == 1) {                        //doing the necessary tasks related to option 1
      pid_t p = fork();                             //forking so as to create a child process which will handle the client request

      if (p == -1) {                                  //erroor handling in case the forking is not done well
        perror("Error in forking\n");
      }

      else if (p == 0) { // child process
        printf("Received message: %s\n", buf.mtext);
        strncpy(buf.mtext, "Hello", sizeof(buf.mtext) - 1);           //storing hello in buf.mtext to send back
        buf.mtype = buf.id;                                               
        if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {                 //sendint the hello message
          perror("msgsnd");
          exit(1);
        }
        exit(0);
      }

      else {
        wait(NULL);                                                       //waiting for the chile process to end
      }
    } // end of option 1


    else if (buf.option == 2) {                                           //doing the necessary tasks for task 2
     pid_t p = fork();
      if (p == -1) {
        perror("Error in forking\n");
      }
      else if (p == 0) {
        
        close(pipe1[0]);                                                    //closing the read enf of the pipe
        dup2(pipe1[1], STDOUT_FILENO);                                      //so that the output of execlp is stored in the write end of the given pipe that is the pipe1
        close(pipe1[1]);                                                    //closing the write end of the pipe      
        execlp("find", "find", ".", "-type", "f", "-name",buf.mtext, (char *)NULL);     //execlp to find the given file which is compared using buf.mtext
        perror("execlp");
        }

    else if(p>0){
        close(pipe1[1]);   //closing the write end of the pipe
        wait(NULL);        //to wait till  the child processed ended
pid_t child2=fork();        //creating another child process to relay the result back                                                
if (child2 == -1) {
            perror("Error in forking child2\n");
            exit(1);
        } 
        else if(child2==0){
            char text[1024];
       int bytes;
        int found=0;
         while ((bytes = read(pipe1[0], text, sizeof(text))) > 0) {   //the no of bytes read is stored  and while there is something to read in the pipe the function will keep on reading
            if (strstr(text, buf.mtext) != NULL) {                         //checking if the file is available
                found = 1;  //found acts as a kind of flag variable telling whether the file exists or not so we can send the result accordingly
                break;
            }
        }
       
        close(pipe1[0]);           //closint the read end of the pipe
        if(found){
            strcpy(buf.mtext, "Yes");            //procedure to send yes if the file is found
          buf.mtype = buf.id;
          if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
            perror("msgsnd");
            exit(1);
          }
        }
        else{
            strcpy(buf.mtext, "No");             //procedure to send no if file is not found
          buf.mtype = buf.id;
          if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
            perror("msgsnd");
            exit(1);
          }
        }

        }//end of child
        else{
          close(pipe1[0]);
          wait(NULL);

        }
      }
    } 
    
    // end of option 2

//     else if(buf.option==3){
      
//     pid_t p = fork();
//       if (p == -1) {
//         perror("Error in forking\n");
//       }
//       else if (p == 0) {
        
//         close(pipe1[0]);
//         dup2(pipe1[1], STDOUT_FILENO);
//         close(pipe1[1]);
//         execlp("find", "find", ".", "-type", "f", "-name",buf.mtext, (char *)NULL);
//         perror("execlp");
//         }
//         else if(p>0){
//           close(pipe1[1]);
//         wait(&status);
//         pid_t pid;
//         pid=fork();
//         if(pid==0){//creating of second child 
// char buffer[4096];
//        ssize_t bytesRead;
//         int found=0;
//          while ((bytesRead = read(pipe1[0], buffer, sizeof(buffer))) > 0) {
//             if (strstr(buffer, buf.mtext) != NULL) {
//                 found = 1;
//                 break;
//             }
//         }
//         if(found){
//             int pipe2[2];
//             pipe(pipe2);
//             pid_t child2;
//             if(child2==0){
//                  close(pipe2[0]);
//         dup2(pipe2[1], STDOUT_FILENO);
//         close(pipe2[1]);

//         // printf("Received message: %s\n", buf.mtext);

//         execlp("wc", "wc", "-w", buf.mtext, (char *)NULL);
//         strcpy(buf.mtext, "yes");
//             }
//             else{
//                 char buffer[4096];
//         int bytes_read;
//          while ((bytes_read = read(pipe1[0], buffer, sizeof(buffer))) > 0) {
//                 strncpy(buf.mtext, buffer, sizeof(buf.mtext));
//                 buf.mtype = buf.id;
                
//                 if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
//                     perror("msgsnd");
//                     exit(1);
//                 }
//             }
            
//             close(pipe2[0]);


//             }


//         }
//         else{//not foundd
//         strcpy(buf.mtext,"THe file was not found");
//          if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
//                     perror("msgsnd");
//                     exit(1);
//                 }

//         }


//         }
//         }



//     }//end of trying to error handle




    else if (buf.option == 3) {           //procedure to handle the word count problem

      pid_t p = fork();

      if (p == -1) {
        perror("Error in forking\n");
      }

      else if (p == 0) {
        close(pipe1[0]);
        dup2(pipe1[1], STDOUT_FILENO);
        close(pipe1[1]);


        execlp("wc", "wc", "-w", buf.mtext, (char *)NULL);
        strcpy(buf.mtext, "yes");
      } else if (p > 0) {
        close(pipe1[1]);
        wait(NULL);

        pid_t child2=fork();
        //error handling
        if (child2 == -1) {
            perror("Error in forking child2\n");
            exit(1);
        }
        if(child2==0){
char buffer[1000];
        int bytes_read;
         while ((bytes_read = read(pipe1[0], buffer, sizeof(buffer))) > 0) {
                strncpy(buf.mtext, buffer, sizeof(buf.mtext));
                buf.mtype = buf.id;
                
                if (msgsnd(msgid, &buf, sizeof(buf) - sizeof(long), 0) == -1) {
                    perror("msgsnd");
                    exit(1);
                }
            }
            
            close(pipe1[0]);
        
        }//close of child2
        else{
          close(pipe1[0]);
          wait(NULL);
        }
      }
    }

    else if(buf.option==4){
              break;
    }

  } // end of while(listening)

  if (msgctl(msgid, IPC_RMID, NULL) == -1) {
    perror("Error in msgctl in line 52\n");
    exit(-4);
  }
}
