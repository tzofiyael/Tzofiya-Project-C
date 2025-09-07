#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "table.h"
#include "first_pass.h"
#include "second_pass.h"
#include "utils.h"
#include "macro_func.h"

#define FILE_END ".as"

void process_file(char* filename);

Symbol *symbol_table = NULL;
int symbol_count = 0;
int symbol_table_size = 0;
int **binary_arr;
int binary_arr_size = 0;
int count_error=0;


int main(int argc, char * argv[])
{
    int i = 0;

    if (argc < 2)
    {
        fprintf (stdout, "\nNo files to read\n");
        return 0;
    }

    while (argv[++i] != NULL)
    {
        process_file(argv[i]);
    }

    return 0;
}

void process_file(char* filename) 
{
    char * orginal_file_name;
    char * file_name_after_macro;
    FILE * file;
    char * file_name;
    FILE * ifp;
    char ending[4] = FILE_END;

    orginal_file_name = (char *)malloc(sizeof(char) * (strlen(filename)));/*Allocate memory for orginal_file_name and copy filename to it.*/
    strcpy(orginal_file_name, filename);
    printf("argv: %s\n",filename);/*Print the name of the input file.*/
    file_name = (char *)malloc(sizeof(char) * (strlen(filename) + strlen(ending) +1));/*Allocate memory for file_name and append the file extension to it.*/
    if (file_name == NULL)
    {
        fprintf(stderr, "\nno space\n");
        return;
    }
    strcpy(file_name, filename);
    strcat(file_name, ending);

    if ((ifp = fopen(file_name, "r")) == NULL)/* Open the input file.*/
    {
        fprintf(stderr, "Error: Unable to open input file:  %s\n", filename);/*If the input file cannot be opened, print an error message and exit the program.*/
        exit(1);
    }

    else /*If the input file can be opened, process macros.*/
    {   
        if(process_macros(orginal_file_name,ifp)!=0)
        {
	    /*If macro processing is successful, allocate memory for file_name_after_macro and copy orginal_file_name to it.*/
            file_name_after_macro = (char *)malloc(sizeof(char) * (strlen(orginal_file_name) + strlen(ending) +1));
            strcpy(file_name_after_macro, orginal_file_name);
            if ((file = fopen(file_name_after_macro, "r")) == NULL)
            {
                fprintf(stderr, "Error: Unable to open input file###:  %s\n",orginal_file_name);/*If the input file after macro processing cannot be opened, print an error message and exit the program.*/
                exit(1);
            }
            else
            {
                if(first_pass(file)==0)/*If the input file after macro processing can be opened, perform the first pass.*/
                {
                 
                    second_pass(file,filename);
                   

                }

               
                    

                free_binary_array();
                free_symbol_table();
                fclose(file);

            }
        }

    }
    /*Free memory used by file_name and file_name_after_macro.*/
    free(file_name);
    free(file_name_after_macro);
}


