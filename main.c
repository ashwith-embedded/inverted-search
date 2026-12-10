#include<stdio.h>
#include<string.h>
#include "inverted_search.h"

int main(int argc, char *argv[])
{
    //Validating the argument count
    if(argc < 2)
    {
        printf("Enter the valid number of argument!");
        return -1;
    }

    //validating the argv
    if(validate_argv(argc, argv) == -2)
    {
        printf("Invalid Extenction!");
        return -1;
    }
    else if(validate_argv(argc, argv) == -3)
    {
        printf("File Not Exist!");
        return -1;
    }
    else if(validate_argv(argc, argv) == -4)
    {
        printf("File Is Empty!");
        return -1;
    }

    filenode *head = NULL;
    if(store_filename(argc, argv, &head) == 0)
    {
        printf("Filename storing unsuccessful!");
        return -1;
    }

    //print_list(head);

    int choice, i;
    HT HT_arr[26];

    for(i = 0;i < 26;i++)
    {
        HT_arr[i].link = NULL;
        HT_arr[i].index = i;
    }

    do
    {
        printf("\n1. Create Database\n2. Display Database\n3. Update Database\n4. Search Database\n5. Save Database\n6. Exit the Program\n\n");
        printf("Enter your choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                Create_Database(&head, HT_arr);
                break;

            case 2:
                Display_Database(HT_arr);
                break;

            case 3:
                Update_Database(HT_arr);
                break;

            case 4:
                Search_Database(HT_arr);
                break;

            case 5:
                Save_Database(HT_arr);
                break;

            case 6:
                printf("Exiting the program...\n");
                break;

            default:
                printf("Enter the valid choice!");
                break;
            
        }
    } while (choice != 6);
    
    
}