#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include"inverted_search.h"

int validate_argv(int argc, char **argv)
{
    int len, i;


    //Checking for .txt extenction
    for(i = 1;i < argc;i++)
    {
        len = strlen(argv[i]);

        if(len < 4)
        {
            return INVALID_EXT;
        }

        if(strncmp(argv[i] + len - 4, ".txt", 4) != 0)
        {
            //printf("File should be .txt");
            return INVALID_EXT;
        }
    }

    //Checking file is present or not
    for(i = 1; i < argc; i++)
    {
        FILE *fptr;

        fptr = fopen(argv[i], "r");

        if(fptr == NULL)
        {
            //printf("Unable to open file: %s\n", argv[i]);
            return FILE_NOT_EXIST;
        }

        fclose(fptr);
    }

    //Checking for file empty
    for(i = 1; i < argc; i++)
    {
        FILE *fptr;

        fptr = fopen(argv[i], "r");

        if(fptr == NULL)
        {
            //printf("Unable to open file: %s\n", argv[i]);
            return EMPTY_FILE;
        }

        fseek(fptr, 0L, SEEK_END);

        if(ftell(fptr) == 0)
        {
            //printf("File is empty!");
            fclose(fptr);
            return EMPTY_FILE;   
        }

        fclose(fptr);
    }

    return SUCCESS;

}

int store_filename(int argc, char **argv, filenode **head)
{
    int i;
    *head = NULL;
    filenode *temp = NULL;
    filenode *current;
    filenode *newnode;

    for(i = 1;i < argc;i++)
    {
        //Checking for duplicates

        current = *head;

        while(current != NULL)
        {
            if(strcmp(current -> filename, argv[i]) == 0)
            {
                break;
            }

            current = current -> link;
        }

        //Skip duplicate filenames
        if(current != NULL)
        {
            continue;
        }

        newnode = malloc(sizeof(filenode));

        if(newnode == NULL)
        {
            return FAILURE;
        }

        strcpy(newnode -> filename, argv[i]);
        newnode -> link = NULL;

        if(*head == NULL)
        {
            *head = newnode;
            temp = newnode;
        }
        else
        {
            temp -> link = newnode;
            temp = newnode; 
        }
    }

    return SUCCESS;

}

void print_list(filenode *head)
{
    while(head != NULL)
    {
        printf("%s ",head -> filename);

        head = head -> link;

    }
}


int Create_Database(filenode **head, HT *HT_arr)
{
    filenode *temp = *head;

    while(temp != NULL)
    {
        FILE *fptr;
        fptr = fopen(temp -> filename, "r");

        if(fptr == NULL)
        {
            return FAILURE;
        }

        if(read_datafile(fptr, temp -> filename, HT_arr) == 0)
        {
            return FAILURE;
        }

        fclose(fptr);

        temp = temp -> link;
    }

    return SUCCESS;
}

int read_datafile(FILE *fptr, char *filename, HT *HT_arr)
{
    char buffer[20];
    int i = 0;
    int ch;

    while((ch = fgetc(fptr)) != EOF)
    {
        if(isalpha(ch) != 0)
        {
            //To avoid buffer overflow
            if(i < sizeof(buffer) - 1)
            {
                buffer[i++] = tolower((unsigned char)ch);
            }
        }
        else
        {
            if(i > 0)
            {
                buffer[i] = '\0';

                if(store_word(buffer, filename, HT_arr) == 0)
                {
                    return FAILURE;
                }

                i = 0;
            }
        }
    }

    if(i > 0)
    {
        buffer[i] = '\0';

        if(store_word(buffer, filename, HT_arr ) == 0)
        {
            return FAILURE;
        }

        i = 0;
    }

    return SUCCESS;

}

int store_word(char *word, char *filename, HT *HT_arr)
{
    int index;

    main_node *temp;
    main_node *prev = NULL;

    sub_node *subtemp;
    sub_node *subprev;

    main_node *mainnew;
    sub_node *subnew;

    //step1 : Calculate hash index
    index = word[0] - 'a';

    //step2 : Traverse mainnode list in sorted order
    temp = HT_arr[index].link;

    while(temp != NULL && strcmp(temp -> word, word) < 0)
    {
        prev = temp;
        temp = temp -> mainlink;
    }

    //Step 3: Check whether the word already exists

    while(temp != NULL && strcmp(temp -> word, word) == 0)
    {
        // Word exists. Search its subnode list.

        subtemp = temp -> sublink;
        subprev = NULL;

        while(subtemp != NULL)
        {
            if(strcmp(subtemp -> f_name, filename) == 0)
            {
                // Same word in same file
                subtemp -> w_count++;
                return SUCCESS;
            }

            subprev = subtemp;
            subtemp = subtemp -> sublink;
        }

        // Word exists, but filename does not exist.

        subnew = malloc(sizeof(sub_node));

        if(subnew == NULL)
        {
            return FAILURE;
        }

        strcpy(subnew -> f_name, filename);
        subnew -> w_count = 1;
        subnew -> sublink = NULL;

        // Append the new subnode
        if(subprev == NULL)
        {
            temp -> sublink = subnew;
        }
        else
        {
            subprev -> sublink = subnew;
        }

        temp -> f_count++;

        return SUCCESS;

    }

    //step 4 : word does not exist creating both nodes

    mainnew = malloc(sizeof(main_node));

    if(mainnew == NULL)
    {
        return FAILURE;
    }

    //Initialize mainnode
    strcpy(mainnew -> word, word);
    mainnew -> f_count = 1;
    mainnew -> mainlink = NULL;
    mainnew -> sublink = NULL;

    subnew = malloc(sizeof(sub_node));

    if(subnew == NULL)
    {
        return FAILURE;
    }

    //Initialise subnode
    strcpy(subnew -> f_name, filename);
    subnew -> w_count = 1;
    subnew -> sublink = NULL;

    mainnew -> sublink = subnew;

    //Step 5: Insert main node in sorted order
    mainnew -> mainlink = temp;

    if(prev == NULL)
    {
        HT_arr[index].link = mainnew;
    }
    else
    {
        prev -> mainlink = mainnew;
    }

    return SUCCESS;
    
}

void hor_line(void)
{
    int i;

    for(i = 0;i < 75;i++)
    {
        printf("-");
    }

    printf("\n");
}

void Display_Database(HT *HT_arr)
{
    int i;

    hor_line();
    printf("\t\t\tDATABASE DISPLAY\n");
    hor_line();


    for(i = 0;i < 26;i++)
    {
        main_node *temp = HT_arr[i].link;

        while(temp != NULL)
        {
            printf("[%d] word : %s , file_count : %d", i, temp -> word, temp -> f_count);

            sub_node *subtemp = temp -> sublink;

            while(subtemp != NULL)
            {
                printf(" -> file : %s, word_count : %d",subtemp -> f_name, subtemp ->w_count );

                subtemp = subtemp -> sublink;
            }

            temp = temp -> mainlink;

            printf("\n");
        }
    }

    hor_line();

}


int Save_Database(HT *HT_arr)
{
    FILE *fptr = fopen("update.txt","w");

    if(fptr == NULL)
    {
        return FAILURE;
    }

    int i;

    for(i = 0;i < 26;i++)
    {
        main_node *temp = HT_arr[i].link;

        while(temp != NULL)
        {
            fprintf(fptr, "#%d;%s;%d;", i, temp -> word, temp ->f_count);

            sub_node *subtemp = temp -> sublink;

            while(subtemp != NULL)
            {
                fprintf(fptr, "%s;%d;", subtemp -> f_name, subtemp -> w_count);

                subtemp = subtemp -> sublink;
            }

            fprintf(fptr, "\n");

            temp = temp -> mainlink;

        }

    }

    fclose(fptr);

    return SUCCESS;
     
}

int Search_Database(HT *HT_arr)
{
    int i, index;
    char word[20];

    printf("\nEnter the word to search : ");
    scanf("%19s",word);

    for(i = 0;word[i] != '\0';i++)
    {
        if(isalpha(word[i]) != 0)
        {
            word[i] = tolower((unsigned char)word[i]);
        }
        else
        {
            printf("Please enter the valid word");
            return FAILURE;
        }
        
    }

    if(word[0] >= 'a' && word[0] <= 'z')
    {
        index = word[0] - 'a';
    }
    else
    {
        return FAILURE;
    }

    main_node *temp = HT_arr[index].link;

    while(temp != NULL)
    {
        if(strcmp(word, temp -> word) == 0)
        {
            sub_node *subtemp = temp -> sublink;

            while(subtemp != NULL)
            {
                printf("file name : %s , word count : %d\n",subtemp -> f_name, subtemp -> w_count);

                subtemp = subtemp -> sublink;
            }

            printf("\n");

            return SUCCESS;

        }

        temp = temp -> mainlink;
    }

    printf("Word not found!\n");

    return FAILURE;

}

int Update_Database(HT *HT_arr)
{
    int index, f_count, i, w_count;
    char word[20];
    char f_name[20];

    FILE *fptr = fopen("update.txt","r");

    if(fptr == NULL)
    {
        return FAILURE;
    }

    while(fscanf(fptr, " #%d;%19[^;];%d;", &index, word, &f_count) == 3)
    {

        //printf("Index = %d, Word = %s, f_count = %d\n", index, word, f_count);

        main_node *mainnew;

        mainnew = malloc(sizeof(main_node));

        if(mainnew == NULL)
        {
            fclose(fptr);
            return FAILURE;
        }

        mainnew -> mainlink = NULL;
        mainnew -> sublink = NULL;
        strcpy(mainnew -> word, word);
        mainnew -> f_count = f_count;

        main_node *temp = HT_arr[index].link;
        main_node *prev = NULL;

        while(temp != NULL)
        {
            if(strcmp(temp -> word, word) < 0)
            {
                prev = temp;
                temp = temp -> mainlink;
            }
            else
            {
                break;
            }
           
        }

        //Insert first
        if(prev == NULL)
        {
            mainnew -> mainlink = HT_arr[index].link;
            HT_arr[index].link = mainnew;
        }
        else
        {
            mainnew -> mainlink = prev -> mainlink;
            prev -> mainlink = mainnew;
        }

        for(i = 0;i < f_count;i++)
        {
            //printf("Filename = %s, w_count = %d\n", f_name, w_count);

            if(fscanf(fptr, "%19[^;];%d;",f_name,&w_count) != 2)
            {
                fclose(fptr);
                return FAILURE;
            }

            sub_node *subnew;
            sub_node *subtemp = NULL;

            subnew = malloc(sizeof(sub_node));

            if(subnew == NULL)
            {
                fclose(fptr);
                return FAILURE;
            }

            strcpy(subnew -> f_name, f_name);
            subnew -> w_count = w_count;
            subnew -> sublink = NULL;
            
            if(mainnew -> sublink == NULL)
            {
                mainnew -> sublink = subnew;
            }
            else
            {
                subtemp = mainnew -> sublink;

                while(subtemp -> sublink != NULL)
                {
                    subtemp = subtemp -> sublink;
                }

                subtemp -> sublink = subnew;
            }
            
        }
    }

    fclose(fptr);
    return SUCCESS;
}

