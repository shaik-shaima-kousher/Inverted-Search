/*
Submitted by: S.Shaima kousher
Submitted on:22-05-2026
This project implements an inverted index using hashing and linked lists in C.
It reads multiple .txt files, extracts words, and stores each word along with the files it appears in and its frequency.
A hash table is used to improve search efficiency based on the first character of the word.
The system supports operations like create, display, search, save, and update.
It avoids duplicate files and handles dynamic data using linked structures.
This approach is useful for fast text searching and document retrieval systems.
*/
#include "inverted.h"

int main(int argc, char *argv[])
{
    F_node *head = NULL;   // linked list to store valid file names
    M_node *HT[27];        // hash table for inverted index

    for(int i = 0; i < 27; i++)
    {
        HT[i] = NULL;      // initialize hash table to NULL
    }

    // flags
    int is_created = 0;    // to check if database is created
    int is_updated = 0;    // to check if database is updated

    // Validate files from command line
    validate_files(argc, argv, &head);

    // Print valid file names
    print_filenames(head);

    int option;

    do
    {
        // menu display
        printf("Select your choice among following operations:\n");
        printf("1. Create Database\n2. Display Database\n3. Save Database\n");
        printf("4. Search\n5. Update Database\n6. Exit\n\nEnter your choice : ");

        scanf("%d", &option);   // read user choice

        switch (option)
        {
            case 1:   // CREATE DATABASE

                if(head == NULL)   // no valid files
                {
                    printf("No valid files\n");
                    break;
                }

                if(is_created == 1)   // already created
                {
                    printf("Database already created\n");
                    break;
                }

                if(is_updated == 1)   // cannot create after update
                {
                    printf("Cannot create after update\n");
                    break;
                }

                create_database(HT, head);   // create database
                is_created = 1;              // update flag
                break;

            case 2:   // DISPLAY DATABASE
                display_database(HT);
                break;

            case 3:   // SAVE DATABASE
                save_database(HT);
                break;

            case 4:   // SEARCH DATABASE
                search_database(HT);
                break;

            case 5:   // UPDATE DATABASE

                if(is_created == 0)   // must create first
                {
                    printf("Create database first\n");
                    break;
                }

                if(is_updated == 1)   // already updated
                {
                    printf("Database already updated\n");
                    break;
                }

                if(update_database(HT, &head) == SUCCESS)   // update database
                {
                    is_updated = 1;   // set update flag
                }
                break;

            case 6:   // EXIT
                break;

            default:  // invalid input
                printf("INFO : Please enter the valid option\n");
        }

    } while(option != 6);   // repeat until exit

    return 0;   // program end
}