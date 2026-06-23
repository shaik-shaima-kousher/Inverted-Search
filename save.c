#include "inverted.h"

void save_database(M_node *HT[])
{
    char backup[25];
    printf("Enter the file name to save the Data Base: ");
    scanf("%s",backup);   // read backup file name

    int length = strlen(backup);   // get length of filename

    // validate .txt extension
    if(length < 4 || strcmp(&backup[length - 4], ".txt") != 0)
    {
        printf("Please enter a valid file (.txt)\n");
        return;
    }

    FILE *fptr = fopen(backup, "w");   // open file in write mode
    if(fptr == NULL)
    {
        printf("File open failed\n");   // check file open error
        return;
    }

    // traverse hash table
    for(int i = 0; i < 27; i++)
    {
        if(HT[i] != NULL)   // check if index has nodes
        {
            M_node *temp = HT[i];

            while(temp != NULL)   // traverse main nodes
            {
                // write main node details
                fprintf(fptr, "#%d;%s;%d;", i, temp->word, temp->file_count);

                S_node *s_temp = temp->sub_link;

                while(s_temp != NULL)   // traverse sub nodes
                {
                    // write sub node details
                    fprintf(fptr, "%s;%d;", s_temp->filename, s_temp->word_count);
                    s_temp = s_temp->sub_link;
                }

                fprintf(fptr, "#\n");   // end of one word entry

                temp = temp->main_link;   // move to next main node
            }
        }
    }

    fclose(fptr);   // close file

    printf("Database saved successfully\n");   // success message
}