#ifndef INVERTED_SEARCH
#define INVERTED_SEARCH

#define INVALID_EXT -2
#define FILE_NOT_EXIST -3
#define  EMPTY_FILE -4
#define SUCCESS 1
#define FAILURE 0

typedef struct sub_node
{
    char f_name[20];
    int w_count;
    struct sub_node *sublink;
}sub_node;

typedef struct main_node
{
    char word[20];
    int f_count;
    sub_node *sublink;
    struct main_node *mainlink;
}main_node;


typedef struct filenode
{
    char filename[20];
    struct filenode *link;
}filenode;

typedef struct HT
{
    int index;
    main_node *link;
}HT;


int validate_argv(int, char **);
int store_filename(int, char **, filenode **);
void print_list(filenode *head);
int Create_Database(filenode **Head, HT *HT_arr);
int read_datafile(FILE *fptr, char *filename, HT *HT_arr);
int store_word(char *word, char *filename, HT *HT_arr);
void Display_Database(HT *HT_arr);
int Save_Database(HT *HT_arr);
int Search_Database(HT *HT_arr);
int Update_Database(HT *HT_arr);
void hor_line(void);


#endif