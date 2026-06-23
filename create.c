#include "inverted.h"

void create_database(M_node *HT[],F_node *head)
{
    F_node *temp = head;     //Initialzing temp pointer with file list node
    while(temp != NULL)      //Traversing file list
    {
        FILE *fptr=fopen(temp->f_name,"r"); //Open each file in read mode
        if(fptr == NULL)                    //If opening file fails return
        {
            printf("File open error: %s\n", temp->f_name);
            return;
        }
        char str[25];
        while((fscanf(fptr,"%s",str)) != EOF)  //Read each word from file
        {
            int index = get_index(str);      //To get the index of each word
            if((HT[index]) == NULL)         //If index is NULL create a main node and sub node
            {
                M_node *new_m_node= malloc(sizeof(M_node)); //Allocate memory for main node
                S_node *new_s_node=malloc(sizeof(S_node));  //Allocate memory for sub node
                HT[index] = new_m_node;                 //Store main node address into hash table index
                strcpy(new_m_node -> word,str);         //Copy that word into main node word
                new_m_node -> file_count = 1;           //Make file count as 1
                new_m_node -> sub_link = new_s_node;    //Store sub node address into main node sub link
                new_m_node -> main_link = NULL;         //Make main link as NULL
                new_s_node -> word_count= 1;            //Make wordcount as 1
                strcpy(new_s_node -> filename,temp -> f_name);  //Copy filename into sub node f_name
                new_s_node -> sub_link = NULL;             //Initialize sub node sub link as NULL
            }
            else
            {                                              //If Hash table index is not NULL
                M_node *temp1 = HT[index];                  //Initialize temp1 with main node address
                M_node *prev = NULL;                        //Initialize prev with NULL
                while(temp1 != NULL)                        //Traversing main node
                {
                    if(strcmp(temp1 -> word,str) == 0)         //Compare word in main node and word
                    {
                        S_node *s_temp = temp1->sub_link;      //Initialize s_temp with sublink in main node
                        S_node *s_prev = NULL;
                        while(s_temp != NULL)
                        {
                            if(strcmp(s_temp->filename,temp->f_name) == 0)
                            {
                               s_temp->word_count += 1;
                                break;
                            }
                            s_prev = s_temp;
                            s_temp = s_temp -> sub_link;
                        }
                        if(s_temp == NULL)
                        {
                            S_node *new_s_node=malloc(sizeof(S_node));
                            new_s_node->word_count= 1;
                            strcpy(new_s_node->filename,temp->f_name);
                            new_s_node->sub_link = NULL;
                            if(s_prev == NULL)
                            {
                                temp1->sub_link = new_s_node;
                            }
                            else
                            {
                                s_prev->sub_link = new_s_node;
                            }
                            temp1->file_count++;
                        }
                        break;
                    }
                    prev = temp1;
                    temp1 = temp1->main_link;
                }
                if(temp1 == NULL)
                {
                    M_node *new_m_node= malloc(sizeof(M_node));
                    S_node *new_s_node=malloc(sizeof(S_node));
                    strcpy(new_m_node -> word,str);
                    new_m_node -> file_count = 1;
                    new_m_node -> sub_link = new_s_node;
                    new_m_node -> main_link = NULL;
                    new_s_node -> word_count= 1;
                    strcpy(new_s_node -> filename,temp -> f_name);
                    new_s_node -> sub_link = NULL;
                    prev->main_link = new_m_node;
                }
            }
        }
        fclose(fptr);
        temp = temp -> link;                        //Move temp
    }
}
