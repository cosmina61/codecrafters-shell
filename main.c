#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  // TODO: Uncomment the code below to pass the first stage
  char x[100];
   char *folder_name;
   
  while(true)
  {
    printf("$ ");
    fgets(x,100,stdin);
    x[strcspn(x, "\n")] = 0;

    char copie[100];
    strcpy(copie,x);

    char copie3[100];
    strcpy(copie3,x);

    char *primul=strtok(x," ");
    char *rest=strtok(NULL,"");
     char cwd[512];

    if(strcmp(copie,"exit")==0)
      break;
    else if(strcmp(copie,"pwd")==0)
    {
     
      getcwd(cwd,sizeof(cwd)); //vreau current working directory, diferit de path 
      printf("%s\n",cwd);
      continue;
    }
    else if(strcmp(primul,"cd")==0)
    {
          if(strcmp(rest,"~")==0)
          {
             chdir(getenv("HOME"));
          }
          else if(chdir(rest)!=0) //chdir schimba current working dir
          {
              printf("cd: %s: No such file or directory\n",rest);
          }

       
       continue;
    }
    else if(strcmp(copie,"type pwd")==0)
    {
      printf("pwd is a shell builtin\n");
      continue;
    }
    else if(strcmp(copie,"type echo")==0)
    {  printf("echo is a shell builtin\n");
      continue;
    }
    else if(strcmp(copie,"type exit")==0)
    {
      printf("exit is a shell builtin\n");
      continue;
    }
    else if(strcmp(copie,"type type")==0)
    {
      printf("type is a shell builtin\n");
      continue;
    }
    else if(strcmp("type",primul)==0)
    {
      char *path=getenv("PATH");
      char copie2[200];
      strcpy(copie2,path);
      
      char *dir=strtok(copie2,":");
      int found=0;
        while(dir!=NULL)
        {
            char fullpath[512];
            snprintf(fullpath, sizeof(fullpath), "%s/%s", dir, rest);

            if(access(fullpath, X_OK) == 0)
            {
                found = 1;
                printf("%s is %s\n", rest, fullpath);
                break;
            }

            dir = strtok(NULL, ":");
        }
    if(found==1)
        continue;
    if(found==0)
    { 
      printf("%s: not found \n",rest);
      continue;
    }
   }
   
  
    if(strcmp(primul,"echo")==0)
    {
      int length=strlen(rest);
      if(rest[0]=='\'' && rest[length-1]=='\'')
      {
        int i;
        for(i=1;i<length-1;i++)
          for()
          printf("%c",rest[i]);
        printf("\n");
      }
      else
        printf("%s \n", rest);
      
    }
    else  
    {
      // printf("%s: command not found \n",copie);
        char *args[50];
        int count = 0;

        char copie_args[100];
        strcpy(copie_args, copie3);   // folosim linia originală

        char *token = strtok(copie_args, " ");
        while(token != NULL) {
            args[count++] = token;
            token = strtok(NULL, " ");
        }

        args[count]=NULL;
        
        pid_t pid=fork();
        if(pid==0)
        {
          //copil 
          execvp(args[0],args);
          //esuat
          printf("%s: command not found\n",args[0]);
          exit(1);
        }
        else{
          //parinte
          wait(NULL);
        }

        /*
      printf("Program was passed %d args (including program name).\n", count);
      
      for(int i=0;i<count;i++)
      {
        if(i==0)
        {
          printf("Arg #0 (program name): %s \n",args[0]);
          
        }
        else
          printf("Arg #%d: %s \n",i,args[i]);
        
      }
          */
      continue;
    }
  }

}

