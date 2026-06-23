#include "inverted.h"

void search_database(M_node *HT[])
{
    char search[25];
    printf("Enter the word you want to insert: ");
    scanf("%s",search);   // read word to search

    int index = get_index(search);   // get hash index

    if(HT[index] != NULL)   // check if index has data
    {
        M_node *temp = HT[index];

        while(temp != NULL)   // traverse main nodes
        {
            if(strcmp(temp->word, search) == 0)   // check word match
            {
                printf("Word found\n");
                printf("%s is present in %d files\n",search,temp->file_count);   // print file count

                S_node *s_temp = temp->sub_link;

                while(s_temp != NULL)   // traverse sub nodes
                {
                    printf("In File: %s -> Count: %d\n",
                           s_temp->filename,
                           s_temp->word_count);   // print file and count

                    s_temp = s_temp->sub_link;   // move next sub node
                }
                return;   // exit after finding word
            }

            temp = temp->main_link;   // move to next main node
        }
    }

    printf("Word not found\n");   // word not present
}