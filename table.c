
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "table.h"
#include "utils.h"



void sort_symbol_table_by_value() {
    int i, j;
    Symbol temp;/*used for swapping the positions of symbols in the symbol table.*/
    /*Perform a bubble sort on the symbol table*/
    for (i = 0; i < symbol_count - 1; i++) {
        for (j = 0; j < symbol_count - i - 1; j++) {
            if (symbol_table[j].value > symbol_table[j+1].value) {
                temp = symbol_table[j];
                symbol_table[j] = symbol_table[j+1];
                symbol_table[j+1] = temp;
            }
        }
    }
}




void insert_symbol_to_symbol_table(char *name, int value, int type, int line_num)
{

    int s=0; /* flag for checking if a symbol with the same name already exists*/
    int i;
    /* check if a symbol with the same name already exists in the table*/
    for (i = 0; i < symbol_count; i++) {
		if (strcmp(symbol_table[i].name, name) == 0) {
		    s= 1;
		}
    }
    if (s == 1)
    {
		print_error(12, line_num);
		return;
    }
    /* check if there is enough space in the symbol table to add a new symbol*/
    if (symbol_count >= symbol_table_size)
    {
		if (symbol_table_size == 0)
		{
		  /* if the symbol table is empty, allocate memory for the initial size of the symbol table*/
		  symbol_table_size = INITIAL_SYMBOL_TABLE_SIZE;
		  symbol_table = malloc(symbol_table_size * sizeof(Symbol));
		}
		else
		{
		  /* if the symbol table is not empty, dynamically reallocate more memory for the symbol table*/
		  symbol_table_size *= 2;
		  symbol_table = realloc(symbol_table, symbol_table_size * sizeof(Symbol));
		}
		if (symbol_table == NULL)
		{
		  /* if memory allocation fails, print an error message and return*/
		  print_error(21, line_num);
		  return;
		}
    }
   /* add the new symbol to the end of the symbol table*/
   strcpy(symbol_table[symbol_count].name, name);
   symbol_table[symbol_count].value = value;
   symbol_table[symbol_count].type = type;
   symbol_count++;
}



void increase_data_symbols_value_by_IC(int IC) 
{
    int i;
    for ( i = 0; i < symbol_count; i++) 
    {
        if (symbol_table[i].type == DATA) 
        {
            symbol_table[i].value += IC;
        }
    }
}




int get_symbol_location_by_name(char *name)
{
    int i;
    for (i = 0; i < symbol_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) 
	{
            return i;
        }
    }
    return -1;/*If no similar names are found*/
}



void change_symbol_type_to_entry(FILE * ifp) 
{
	int i;
	char line[MAX_LINE_LEN];
	char *str;
	while ( fgets(line, MAX_LINE_LEN, ifp) != NULL)
	{
		 str = strtok(line, " \t\n");
		 if(str!=NULL)
		 {
			if (strcmp(str, ".entry") == 0)
			{
				str = strtok(NULL, " \t\n");
				for (i = 0; i < symbol_count; i++) 
				{
					if (strcmp(symbol_table[i].name, str) == 0) 
					{
					    symbol_table[i].type = ENTRY;
					    
					}
				 }
				 continue;
				   
				   
			
			}
			else
				 continue;
		  }
	}
   
}

void free_symbol_table() 
{
    if (symbol_table != NULL) 
    {
        free(symbol_table);
        symbol_table = NULL;
        symbol_count = 0;
        symbol_table_size = 0;
    }
}



