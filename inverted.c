#include "inverted.h"

/* Function definitions */
void validate_files(int argc,char *argv[], F_node **head)
{
    if(argc >= 2)   // check minimum number of arguments
    {
        for(int i=1;i<argc;i++)   // iterate through command line files
        {
            char *dotindex=strrchr(argv[i],'.');   // find extension
            if(dotindex != NULL)   // check if extension exists
            {
                if(((strcmp(dotindex,".txt")) == 0))   // check .txt file
                {
                    FILE *fptr = fopen(argv[i],"r");   // open file
                    if(fptr != NULL)   // check file exists
                    {
                        fseek(fptr, 0, SEEK_END);   // move to end
                        if(ftell(fptr) > 0)   // check file not empty
                        {
                            int duplicate=0;
                            for(int j=1;j<i;j++)   // check duplicates in argv
                            {
                                if(strcmp(argv[i],argv[j]) == 0)
                                {
                                    duplicate=1;   // duplicate found
                                    break;
                                }
                            }
                            if(duplicate == 0)   // if not duplicate
                            {
                                printf("Inserting file :%s\n",argv[i]);
                                insert_last(head,argv[i]);   // insert into list
                            }
                        }
                        fclose(fptr);   // close file
                    }
                }
            }
        }
    }
    else
    {
        printf("More than or two arguments are needed\n");   // insufficient args
        return;
    }
}

int insert_last(F_node **head, char *f_name)
{
    F_node *new = malloc(sizeof(F_node));   // allocate new node
    if(new == NULL)
    {
        return FAILURE;   // malloc failed
    }

    strcpy(new->f_name, f_name);   // copy filename
    new->link = NULL;              // set link to NULL

    if(*head == NULL)   // if list empty
    {
        *head = new;    // first node
        return SUCCESS;
    }

    F_node *temp = *head;
    while(temp->link != NULL)   // traverse to last
    {
        temp = temp->link;
    }

    temp->link = new;   // insert at end

    return SUCCESS;
}

int print_filenames(F_node *head)
{
    F_node *temp = head;
    printf("Valid files are:");
    while(temp != NULL)   // traverse list
    {
        printf(" ->%s",temp->f_name);   // print filename
        temp = temp->link;
    }
    printf("->NULL\n");   // end of list
}

int get_index(char *word)
{
    int index=0;

    if(((word[0]) >= 97)&&((word[0] <= 122)))   // lowercase letter
    {
        index = word[0] - 'a';
        return index;
    }
    else if(((word[0]) >= 65)&&((word[0] <= 90)))   // uppercase letter
    {
        index = word[0] - 'A';
        return index;
    }
    else
    {
        index = 26;   // special characters
        return index;
    }
}

void insert_first(F_node **head, char *filename)
{
    F_node *new = malloc(sizeof(F_node));   // allocate node
    strcpy(new->f_name, filename);          // copy filename
    new->link = *head;                      // link to current head
    *head = new;                            // update head
}

int check_duplicates(F_node *head, char *filename)
{
    while(head != NULL)   // traverse list
    {
        if(strcmp(head->f_name, filename) == 0)
            return SUCCESS;   // duplicate found

        head = head->link;
    }
    return FAILURE;   // no duplicate
}