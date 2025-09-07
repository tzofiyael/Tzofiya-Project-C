#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"
#include "table.h"


/* Helper function to check if a string is a valid symbol*/
int isSymbol(char *word,int line_num)
{
    int len = strlen(word);
    int i = 0,j;
    int num_forbidden_words = 27;
    char forbidden_words[][10] = {
					    ".data:", ".string:", ".extern:", ".entry:", "mov:", "cmp:", "add:", "sub:", "lea:", 
					    "not:", "clr:", "Inc:", "Dec:", "jmp:", "bne:", "red:", "prn:", "jsr:", "rts:", "stop:",
					    "r0:","r1:","r2:","r3:","r4:","r5:","r6:","r7:"
		                  };
    /* Check if the string matches any of the forbidden words*/
    for (j = 0; j < num_forbidden_words; j++) 
    {
        if (strcmp(word, forbidden_words[j]) == 0) 
        {
		    /* If the string matches a forbidden word, report an error and return 0*/
                    print_error(22, line_num);
		    return 0;
                   
        }
    }

    /* Check if first character is alphabetic*/
    if (!isalpha(word[i]))
    {
   	 return 0;
    }

    /* Check if symbol length is within the limit of 30 characters*/
    if (len > MAX_SYMBOL_NAME_LEN)
    {
	print_error(5, line_num);
    	return 0;
    }

    /* Iterate through the symbol, checking each character*/
    while (i < len)
    {
	    /* If we encounter a colon, make sure it's at the end of the symbol*/
	    if (word[i] == ':')
	    {
		    if (i != len-1)
		    {
		  	return 0;
		    }
		    else
		    {
			return 1;  /* If the symbol ends with a colon, it's a valid symbol*/
		    }
	    }
	    /* If we encounter a non-alphanumeric character, it's not a symbol*/
	    if (!isalnum(word[i]))
	    {
	    	return 0;
	    }

	    i++;
    }

    /* If we've iterated through the entire string without finding a colon, it's not a symbol*/
    return 0;
}


int isRegister(char* str)
{
    if (strlen(str) == 2 && str[0] == 'r' && str[1] >= '0' && str[1] <= '7') 
    {
           return str[1] - '0'; /*return the digit adjacent to 'r' as an integer*/
    } 
    else 
    {
        return -1; /*return -1 to indicate an invalid register*/
    }
}

void removeSpacesBinary(char* str) 
{
    int i = 0, j = 0;
    while (str[i] != '\0') {
        if (str[i] != ' ') {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}


void removeSpaces(char* str) 
{
    int i, j;
    for (i = 0, j = 0; i<strlen(str); i++) 
    {
        if (str[i] != ' ' && str[i] != '\t') /* Check if the current character is not a space or tab */
	{
            str[j++] = str[i];/* If the current character is not a space or tab, copy it to the new position */
        }
    }
    str[j] = '\0'; /* Add null terminator to the end of the new string */
}


void trim(char *str) 
{
    int len = strlen(str);
    int start = 0, end = len - 1;
    /* Find the index of the first non-space and non-tab character */
    while (start < len && (str[start] == ' ' || str[start] == '\t')) 
    {
        start++;
    }
    /* Find the index of the last non-space and non-tab character */
    while (end > start && (str[end] == ' ' || str[end] == '\t')) 
    {
        end--;
    }
    /* Terminate the string at the index of the last non-space and non-tab character */
    str[end + 1] = '\0';
    /* If the string was trimmed from the beginning, move the rest of the string to the beginning */
    if (start > 0) 
    {
        memmove(str, str + start, end - start + 2);
    }
}


void print_error(int error_num, int line_number)
{
	count_error++;/*increasing a global count_error variable each time it is called.*/
	switch(error_num)
	    {
		case 1: fprintf(stderr,"Error in line %d: Line exceeds maximum length of 80 characters.\n",line_number);
		break;
		case 2: fprintf(stderr,"Error in line %d: Missing name of macro.\n",line_number);
		break;
		case 3: fprintf(stderr,"Error in line %d: Invalid characters after endmacro.\n",line_number);
		break;
		case 4: fprintf(stderr,"Error in line %d: Undefined first word in line.\n",line_number);
		break;
		case 5: fprintf(stderr,"Error in line %d: Label name exceeds maximum length.\n",line_number);
		break;
		case 6: fprintf(stderr,"Error in line %d: Invalid addressing method for target operand.\n",line_number);
		break;
		case 7: fprintf(stderr,"Error in line %d: Missing comma between operands.\n",line_number);
		break;
		case 8: fprintf(stderr,"Error in line %d: Superfluous commas.\n",line_number);
		break;
		case 9: fprintf(stderr,"Error in line %d: Invalid addressing method for the source operand.\n",line_number);
		break;
		case 10: fprintf(stderr,"Error in line %d: Macro name is already in use.\n",line_number);
		break;
		case 11: fprintf(stderr,"Error in line %d: The comma should be between the two operands.\n",line_number);
		break;
		case 12: fprintf(stderr,"Error in line %d: Symbol is already declared.\n",line_number);
		break;
		case 13: fprintf(stderr,"Error in line %d: Label name not recognized.\n",line_number);
		break;
		case 14: fprintf(stderr,"Error in line %d: Missing string after .string.\n",line_number);
		break;
		case 15: fprintf(stderr,"Error in line %d: Missing lable name.\n",line_number);
		break;
		case 16: fprintf(stderr,"Error in line %d: No additional characters should come after the name of the symbol.\n",line_number);
		break;
		case 17: fprintf(stderr,"Error in line %d: Missing operand.\n",line_number);
		break;
		case 18: fprintf(stderr,"Error in line %d: Invalid operand.\n",line_number);
		break;
		case 19: fprintf(stderr,"Error in line %d: No additional characters should appear after the operands.\n",line_number);
		break;
		case 20: fprintf(stderr,"Error in line %d: Missing parameter after .data.\n",line_number);
		break;
		case 21: fprintf(stderr,"Error: Out of memory.\n");
		break;
		case 22: fprintf(stderr,"Error in line %d: Invalid lable name.\n",line_number);
		break;
		case 23: fprintf(stderr,"Error in line %d: Missing lable name.\n",line_number);
		break;
		case 24: fprintf(stderr,"Error in line %d: This instruction should not receive an operand.\n",line_number);
		break;
		case 25: fprintf(stderr,"Error in line %d: This instruction should not receive a source operand.\n",line_number);
		break;
		case 26: fprintf(stderr,"Error in line %d: No additional characters should appear after the instruction name in line.\n",line_number);
		break;
		case 27: fprintf(stderr,"Error in line %d: Missing closing parenthesis for the operands.\n",line_number);
		break;
		case 28: fprintf(stderr,"Error in line %d: Missing opening parenthesis before the operands.\n",line_number);
		break;
		case 29: fprintf(stderr,"Error in line %d: Missing opening and closing brackets before the operands.\n",line_number);
		break;
		case 30: fprintf(stderr,"Error in line %d: There are unnecessary brackets.\n",line_number);
		break;
		case 31: fprintf(stderr,"Error in line %d: Invalid lable name.\n",line_number);
		break;
		case 32: fprintf(stderr,"Error in line %d: Missing opening quotation mark after .string.\n",line_number);
		break;
		case 33: fprintf(stderr,"Error in line %d: Missing closing quotation mark after .string.\n",line_number);
		break;
		case 34: fprintf(stderr,"Error in line %d: Parameter outside of range in .data.\n",line_number);
		break;
		case 35: fprintf(stderr,"Error in line %d: No additional characters should appear after the string that appears in dashs after .string.            \n",line_number);
		break;
		case 36: fprintf(stderr,"Error in line %d: Missing directivempt or instruction after the label name.\n",line_number);
		break;
		case 37: fprintf(stderr,"Error in line %d: Invalid parameter in data.\n",line_number);
		break;
		case 38: fprintf(stderr,"Error in line %d: Decimal number not allowed in (over 12 bits) .data\n",line_number);
		break;
		case 39: fprintf(stderr,"Error in line %d: There must be no space between the symbol and the opening bracket\n",line_number);
		break;
		case 40: fprintf(stderr,"Error in line %d: Parameter outside of range (over 12 bits)\n",line_number);
		break;
		case 41: fprintf(stderr,"Error in line %d: relocatable symbol cannot be declared as external.\n",line_number);
		break;


    }
}

void free_binary_array() 
{
    int i;
    if(binary_arr!=NULL){
    for (i = 0; i < binary_arr_size; i++) 
    {
        free(binary_arr[i]);
    }
    free(binary_arr);
    binary_arr=NULL;
    binary_arr_size = 0;
    }
}


