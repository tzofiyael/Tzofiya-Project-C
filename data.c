
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "data.h"
#include "table.h"
#include "utils.h"
#include "validation.h"
#include "first_pass.h"

int if_word_is_string(char *word,char *line,char *copy_line ,int DC ,int L , int line_num)
{
	
	char * str;
	str = strtok(NULL, "\n");/* Get the next token (word) from the input line*/
	if(str!=NULL)
	{
		check_string(word,copy_line,line_num);/* Check if the line is a valid*/
		while (*str != '\0' )/*Iterate over each character within the string*/
		{
			if ((*str != '\"' )&& (*str != '\''))/*If the character is not a double or single quote*/
			{
				/* Convert the character to binary format*/
				first_pass_convert_decimal_to_Binary(*str);
				L++;
			}
			str++;

		}
		first_pass_convert_decimal_to_Binary('\0');/* Add the null terminator character to the binary code*/
		L++;
		DC += L;
	}
	else/*If missing string after the promot .string*/
		print_error(14,line_num);
	
	return DC;
}


int if_word_is_data(char *word,char *line,char *copy_line ,int DC ,int L, int line_num)
{
	char *endptr;
	char * str;
	int num;
	check_data_continuation(word,copy_line,line_num);/* Check if the line is a valid*/
	str = strtok(NULL, "\n");/* Get the next token (word) from the input line*/
	if(str!=NULL)
	{
		char *comma = strchr(str, ',');
		while (comma != NULL)
		{
			/* Convert each number in the line from decimal to binary */
			L++;
			num = strtol(str, &endptr, 10);
			if (str != endptr) 
			{ 
				first_pass_convert_decimal_to_Binary(num);
			}
			str = comma + 1;/* move the string pointer to the next data element*/
			comma = strchr(str, ',');/* locate the next comma in the string*/
		}	
		/* Convert the last number in the line from decimal to binary */		
		L++; 
		num = strtol(str, &endptr, 10);
		if (str != endptr)/* conversion succeeded */ 
		{ 
			first_pass_convert_decimal_to_Binary(num);
		}
		DC += L;
	}
	return DC;				
}


void if_word_is_extern(char *word,int line_num)
{
	word = strtok(NULL, " \t\n");/*Get the next token (word) from the input line*/
	if (word == NULL )/* If the word is null, print an error and return */
	{
		print_error(15,line_num);
				
	}
	else if(word != NULL)
	{
		if(extern_and_entry_symbol_validation(word,line_num)!= 0)/*Checks the correctness of the symbol that appears after the prompt word.*/
		{
			insert_symbol_to_symbol_table(word, 0, 2,line_num);/* Add the symbol to the symbol table as an external symbol with value 0 */
			word = strtok(NULL, "\n");
			if(word!=NULL)/* If there are additional characters in the input line, print an error */
			{
			  	   print_error(16, line_num);
			}
		}
		else if(extern_and_entry_symbol_validation(word,line_num)== 0)
				print_error(31, line_num);				
	}
}


void if_word_is_entry(char *word,int line_num)
{
	int temp=0;
	word = strtok(NULL, " \t\n");
	if (word != NULL )
	{
		if(extern_and_entry_symbol_validation(word,line_num)!= 0)/*Checks the correctness of the symbol that appears after the prompt word.*/
		{
			/*Checking that a symbol defined as external is not also defined as entry*/
			temp = get_symbol_location_by_name(word);
			if(temp != (-1))
			{
				if(symbol_table[temp].type == EXTERNAL)
				{
					print_error(41,line_num); 
					return;/*continue*/ 
				}
			}
			word = strtok(NULL, "\n");
			if(word==NULL)
			{
				return;/*continue*/
			}
			else/* If there are additional characters after the symbol name in the input line, print an error */
				print_error(16, line_num);
		}
		else /*If the symbol name isnt valid*/
			print_error(31, line_num);
				
	}
	else/*If missing symbol name after .entry*/
		print_error(15, line_num);
}


