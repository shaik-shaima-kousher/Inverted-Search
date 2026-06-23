#include "inverted.h"

void display_database(M_node *HT[])
{
    printf("Index\tWord\tFileCount\tFileName\tWordCount\n"); //Printing data from hash table
    for(int i = 0;i< 27;i++)
    {
        if(HT[i] != NULL)
        {
            M_node *temp = HT[i];  //Initializing temp with main node address

            while(temp != NULL)   // Traverse main nodes
            {
                S_node *s_temp = temp->sub_link;

                while(s_temp != NULL)   // Traverse sub nodes
                {
                    printf("%d\t%s\t%d\t\t%s\t%d\n",
                           i,
                           temp->word,
                           temp->file_count,
                           s_temp->filename,
                           s_temp->word_count);   //Printing Index,word,filecount,filename and wordcount

                    s_temp = s_temp->sub_link;  //Moving subnode link to next link
                }

                temp = temp->main_link;  //Moving main node link to next link
            }
        }
    }
}
