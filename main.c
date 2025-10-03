#include<stdio.h>
#include<string.h>

#define EXIT_SUCCESS 1
#define EXIT_FAILURE 0
#define LSH_RL_BUFSIZE 1024
#define LSH_TOK_BUFSIZE 64
#define LSH_TOK_DELIM " \t\r\n\a"
char* lsh_readline()
{
    //so here the main problem is memory management since we dont know the size of the input the user is gonna give
    //So we will allocate a certain memory, if the input exceeds that memory, we will reallocate or allocate more memory
    int size = LSH_RL_BUFSIZE;
    int position=0;
    int c;
    char* buffer;
    buffer = malloc(sizeof(char)* size); //dynamically allocate memory to buffer
    if(!buffer)
    {
        fprintf(stderr,"allocation error\n");
        exit(EXIT_FAILURE);
    }
    while(1)
    {
        c=getchar();
        if(c==EOF || c=='\n')
        {
            buffer[position]='\0';
            return buffer;
        }
        else{
            buffer[position]=c;
        }
        position++;
        if(position>=size)
        {
            size+=LSH_RL_BUFSIZE;
            buffer = realloc(buffer,size);
            if(!buffer)
            {
                fprintf(stderr,"allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}


char** lsh_splitline(char* line) //pass the line we took as arguement
{
    //take each word as a token
    int bufsize = LSH_TOK_BUFSIZE;
    int position=0;
    char** tokens = malloc(bufsize * sizeof(char*));
    char* token;
    if(!tokens) //if allocation failed
    {
        fprintf(stderr,"allocation error\n");
        exit(EXIT_FAILURE);
    }
    token =strtok(line,LSH_TOK_DELIM);
    while(token!=NULL)
    {
        tokens[position]=token; //assign the token in the buffer to process
        position++;
        if(position>=bufsize) //if there are more tokens that the present buffersize
        {
            bufsize+=LSH_TOK_BUFSIZE;
            tokens = realloc(tokens,bufsize * sizeof(char*)); //reallocate
            if(!tokens)
            {
                fprintf(stderr,"allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
        token=strtok(NULL,LSH_TOK_DELIM); //delimiter to distinguish
    }
    tokens[position]=NULL;
    return tokens;
}
int lsh_loop()//read and interpret
{
    //so in this, 3 steps are mainly needed:
    //1.read
    //2.parse
    //3.execute
    char *line; //readline from stdin
    char **args; //to parse it
    int status; //to execute the commands passed
    do{
        printf(">");
        line = lsh_readline(); //function to read line
        args = lsh_splitline(line); //function to parse the commands
        status = lsh_execute(); //function to execute the commands

        free(line);
        free(args);
    }while(status);
}
int main()
{
    //basic structure of shell

    lsh_loop(); //call

    return EXIT_SUCCESS; //terminate
}