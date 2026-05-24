#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


#define BUFFER_SIZE 100

typedef struct node {
    char * string;
    struct node * next;
} node_t;



char * getCmdFromHist(char* num,int counter,node_t * head)
{
int index;
if(strncmp(num,"!!",2)==0) index =1;
else { 

 char num_str[BUFFER_SIZE]; 
    int i = 0, j = 1;
    while (num[j] >= '0' && num[j] <= '9') {
        num_str[i] = num[j];
        i++;
        j++;
    }
    num_str[i] = '\0'; 
    index = atoi(num_str); 
	

if(index < 1) {      return NULL;         }
}


if(counter < index ) {  return "nohist";         } 
node_t * current = head;

    while (current != NULL && counter-index>0 ) {
        current = current->next;
		index++;
    }
	if(current!=NULL) return current->string;

	return NULL;





}



void print_list(node_t * head,int counter) {
    node_t * current = head;
	if(counter == 0 ) { perror("error"); return;  } 
    while (current != NULL) {
        printf("%d 	 %s\n", counter,current->string);
        current = current->next;
	counter--;
    }
}



int main(void)
{
    close(2);
    dup(1);
    char command[BUFFER_SIZE];

    node_t * head = NULL;
	int Commandscounter =0;
		
	
    while (1)
    {
        fprintf(stdout, "my-shell> ");
        memset(command, 0, BUFFER_SIZE);
        fgets(command, BUFFER_SIZE, stdin);
        if(strncmp(command, "exit", 4) == 0)
        {
            break;
        }
	char * pch;
	char *argv[BUFFER_SIZE];
	int i=1;
	int len = strlen(command);
	char last;

    if (len > 0)
        last = command[len-2]; 
int background = 0; 
if(last == '&') { background =1; command[len-2]='\0'; } 
else command[len-1] = '\0';
int nohist =0;
int hstcmd=0;
int wewe =0;
int lengg;
if(strncmp(command,"!",1)==0)
{
	
	wewe =1;
	char * cmd = getCmdFromHist(command,Commandscounter,head);
	if(cmd!=NULL) { if(strcmp(cmd,"nohist")==0) nohist =1; 
	else nohist=0; } 
	if(cmd != NULL && !nohist) 
	{
 	memset(command, 0, BUFFER_SIZE);
	
	if(cmd != NULL) { 
	 lengg = strlen(cmd);
	char last;

    if (len > 0)
        last = cmd[lengg-1]; 
 background = 0; 
char copy[BUFFER_SIZE];
strcpy(copy,cmd);
if(last == '&') {  background =1; copy[lengg-1]='\0'; } 



 strcpy(command, copy);   } 
	 }

}
int emptycmd =0;

 char cmdd[BUFFER_SIZE];
if(cmdd != NULL) {  strcpy(cmdd, command);   }
 char * testifempty = strtok(cmdd," ");
if (testifempty == NULL ) emptycmd =1;
else emptycmd=0; 

i=1;
int firstcommandfound =0 ;
int lettersfound = 0;
int jj=0;
while(!firstcommandfound && !emptycmd)
{
if(isspace(command[jj]) && !lettersfound) jj++;
else if(!isspace(command[jj]))  { jj++; lettersfound =1;  } 
else if(isspace(command[jj]) && lettersfound) firstcommandfound=1;


}
argv[0] = (char *) malloc(BUFFER_SIZE);
strncpy(argv[0],command,jj);
argv[0][jj+1] = '\0';

char * firstcmd = strtok(argv[0]," ");

	//inserting to a list of nodes 

if(!nohist && !emptycmd) {	
node_t* toAdd = (node_t*) malloc(sizeof(node_t));
    toAdd->string = (char*) malloc(strlen(command)+2);

if(background==1)  {  

int length = strlen(command);
char * newcmd=(char*) malloc(strlen(command)+2);
strcpy(newcmd,command);
newcmd[length] = '&';
strcpy(toAdd->string, newcmd);


} 
 else   strcpy(toAdd->string, command);

    toAdd->next = head;
    head = toAdd;
	Commandscounter++;
}



if(!emptycmd && (strncmp("history",firstcmd,7)==0 || hstcmd==1 || strncmp("exit",firstcmd,4)==0)) { 





	pch = strtok (command+jj," ");
	argv[1]=pch;  
	i=1;   


}






else 

{
i=0;
pch = strtok (command," ");
	argv[0]=pch;   



}

  while (pch != NULL)
  {
   	 i++;
	pch = strtok (NULL, " ");
	argv[i]=pch;
	

  }
	fflush(stdout);
	pid_t pid = fork();

if (pid == 0) 
{
if(strncmp(argv[0],"history",7)==0 ) 
	{

 print_list(head,Commandscounter); 
break;

	}
  else  { int x ; if(!emptycmd) x = execvp(argv[0], argv);    if(x<0 && !nohist) perror("error"); if(nohist) printf("No History\n");  break;   } 

}

 else if(pid>0) {
  if(!background)   waitpid(pid,NULL,0);
   
}
else if(pid<0) {perror("error"); exit(1); } 


       
    }

    return 0;
}
