#include <stdio.h>

#ifndef TABLE_H
#define TABLE_H

#define MAX_SYMBOL_NAME_LEN 31
#define INITIAL_SYMBOL_TABLE_SIZE 100
#define MAX_LINE_LEN 81

/* -------------------- */

/*symbol table*/
typedef struct {
    char name[MAX_SYMBOL_NAME_LEN];
    int value;
    enum {CODE, DATA, EXTERNAL, ENTRY} type;
} Symbol;


/* -------------- globals definitions--------------*/
extern Symbol *symbol_table;
extern int symbol_count;
extern int symbol_table_size;


/* ------ functions --------*/

/*
	The sort_symbol_table_by_value function sorts the symbol table by the value of each symbol in ascending order.
	The function uses a simple bubble sort algorithm to sort the symbol table in ascending order by value. 
	The algorithm works by comparing the value of each symbol with the value of the next symbol in the array. 
	If the value of the current symbol is greater than the value of the next symbol, their positions are swapped. 
	This comparison and swap process continues until all symbols have been compared and sorted.
*/
void sort_symbol_table_by_value();



/*
	The insert_symbol_to_symbol_table function inserts a new symbol into the symbol table.
	The function first checks if a symbol with the same name already exists in the table. 
	If it does, the function prints an error message and returns without inserting the new symbol. 
	If no symbol with the same name is found,the function checks if there is enough space in the symbol table to add a new symbol. 
	If there is not enough space, the function dynamically reallocates more memory to the symbol table. 
	Finally, the function adds the new symbol to the end of the symbol table.
	@param  name: a char pointer to the name of the symbol to be inserted
	@param value: an int value representing the value of the symbol to be inserted
	@param type: an int value representing the type of the symbol to be inserted
	@param line_num: an int value representing the line number in the source code where the symbol is being inserted

*/
void insert_symbol_to_symbol_table(char *name, int value, int type, int line_num);


/*
	The increase_data_symbols_value_by_IC function increases the value of all DATA symbols in the symbol table by the given instruction count (IC).
	The function loops through all symbols in the symbol table and checks if their type is DATA. If a symbol's type is DATA,
	its value is increased by the given IC value.
	Note: This function assumes that the symbol table has already been populated with all symbols, including DATA symbols.
	@param IC The instruction count to increase the value of the symbols by.
*/
void increase_data_symbols_value_by_IC(int IC);


/*
	The get_symbol_location_by_name function searches the symbol table for a symbol with a given name and returns its location in the table.
	The function loops through all symbols in the symbol table and checks if their name matches the given name.
	If a match is found, the function returns the location of the symbol in the table. If no match is found,
	the function returns the value of i, which is equal to symbol_count, indicating that no symbol with that name was found.
	Note: This function assumes that the symbol table has already been populated with all symbols.
	@param name A pointer to a string containing the name of the symbol to search for.
	@return the location of the symbol in the table.
*/
int get_symbol_location_by_name(char *name);

/*
	The change_symbol_type_to_entry function searches for .entry directives in an input file and updates the corresponding symbols in the symbol table to type 		ENTRY.
	The function reads each line of the input file and uses strtok() to tokenize each line. If the first token is ".entry",
	the next token is assumed to be the name of the symbol to be marked as ENTRY. The function then loops through the symbol table
	to find the symbol with the matching name and changes its type to ENTRY.
	Note: This function assumes that the symbol table has already been populated with all symbols, including those that may be marked as ENTRY.
	@param ifp A pointer to the input file to be searched for .entry directives.
*/
void change_symbol_type_to_entry(FILE * ifp);


/*
	free all table memory allocation
*/
void free_symbol_table();

#endif

