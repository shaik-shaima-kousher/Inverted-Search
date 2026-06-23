#include "inverted.h"

int update_database(M_node *HT[], F_node **head)
{
    char fname[20];   // buffer for filename
    char word[25];    // buffer for words

    printf("Enter the file name: ");
    scanf("%s", fname);

    // check extension exists
    if (strchr(fname, '.') == NULL)
    {
        printf("%s -> Invalid (No extension)\n", fname);
        return FAILURE;
    }

    // check proper .txt extension
    char *dot = strrchr(fname, '.');   // get last dot
    if (dot == NULL || strcmp(dot, ".txt") != 0)
    {
        printf("%s -> Invalid (Not .txt file)\n", fname);
        return FAILURE;
    }

    // check duplicate file
    if (check_duplicates(*head, fname) == SUCCESS)
    {
        printf("%s -> Invalid (Duplicate file)\n", fname);
        return FAILURE;
    }

    FILE *fptr = fopen(fname, "r");   // open file
    if (fptr == NULL)
    {
        printf("%s -> File not found\n", fname);
        return FAILURE;
    }

    // check empty file
    fseek(fptr, 0, SEEK_END);
    if (ftell(fptr) == 0)
    {
        printf("INFO: Empty file, added but not indexed\n");
        insert_first(head, fname);   // add file to list
        fclose(fptr);
        return SUCCESS;
    }
    rewind(fptr);   // reset pointer

    insert_first(head, fname);   // insert file into list

    printf("%s -> File added, updating database...\n", fname);

    while (fscanf(fptr, "%s", word) != EOF)   // read words
    {
        int index = get_index(word);   // get hash index

        M_node *temp = HT[index];   // main node pointer
        M_node *prev = NULL;        // previous pointer

        if (temp == NULL)   // if no main node
        {
            M_node *new_main = malloc(sizeof(M_node));
            strcpy(new_main->word, word);
            new_main->file_count = 1;
            new_main->main_link = NULL;
            new_main->sub_link = NULL;

            S_node *new_sub = malloc(sizeof(S_node));
            strcpy(new_sub->filename, fname);
            new_sub->word_count = 1;
            new_sub->sub_link = NULL;

            new_main->sub_link = new_sub;
            HT[index] = new_main;   // insert into hash table
        }
        else
        {
            int word_found = 0;   // flag

            while (temp != NULL)   // traverse main nodes
            {
                if (strcmp(temp->word, word) == 0)
                {
                    word_found = 1;

                    S_node *sub_temp = temp->sub_link;
                    int file_found = 0;

                    while (sub_temp != NULL)   // traverse sub nodes
                    {
                        if (strcmp(sub_temp->filename, fname) == 0)
                        {
                            sub_temp->word_count++;   // increment count
                            file_found = 1;
                            break;
                        }

                        if (sub_temp->sub_link == NULL)
                            break;

                        sub_temp = sub_temp->sub_link;
                    }

                    if (!file_found)   // new file for existing word
                    {
                        S_node *new_sub = malloc(sizeof(S_node));
                        strcpy(new_sub->filename, fname);
                        new_sub->word_count = 1;
                        new_sub->sub_link = NULL;

                        sub_temp->sub_link = new_sub;   // attach sub node
                        temp->file_count++;            // increment file count
                    }

                    break;
                }

                prev = temp;
                temp = temp->main_link;   // move next
            }

            if (!word_found)   // if word not found
            {
                M_node *new_main = malloc(sizeof(M_node));
                strcpy(new_main->word, word);
                new_main->file_count = 1;
                new_main->main_link = NULL;
                new_main->sub_link = NULL;

                S_node *new_sub = malloc(sizeof(S_node));
                strcpy(new_sub->filename, fname);
                new_sub->word_count = 1;
                new_sub->sub_link = NULL;

                new_main->sub_link = new_sub;

                if (prev == NULL)          // safety check
                    HT[index] = new_main;
                else
                    prev->main_link = new_main;   // link main node
            }
        }
    }

    fclose(fptr);   // close file

    printf("Database updated successfully\n");
    return SUCCESS;
}