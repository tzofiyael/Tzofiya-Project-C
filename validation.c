#include "validation.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int isValidOperand(char* operand, char** label_names, int count_label_names, int line_num)
{
    int num;
    int i,j;
    /* Check if the operand is a valid register*/
    if (isRegister(operand)!=(-1))
    {
        return 1;
    }
    /* Check if the operand is a valid immediate */
    else if (operand[0] == '#')
    {
		/* check if the rest of the string is a valid decimal integer*/
		i = 1;
		while (isdigit(operand[i]))
		{
		    i++;
		}
		num = atoi(operand + 1);
		if((num > 2047) || (num < (-2048)))
		{
			print_error(40,line_num);
		}
		return 1;
    }
    else /* assume the operand is a label and check if it exists in the symbol table*/
    {
		for (j = 0; j < count_label_names; j++)
		{
		    if (strcmp(operand, label_names[j]) == 0)
		    {
		        return 1;
		    }
		}
    }

    return 0; /*the operand is not a register, immediate, or label*/

}


int validation_case_3(char *line,int line_num)
{
    char* ptr = strchr(line,'(');
	if(ptr)
	{
		/* Check if the line contains a left parenthesis */
		if (ptr != NULL && ((*(ptr-1) == ' ')|| (*(ptr-1) == '\t')))/* Check if the left parenthesis is preceded by a space or a tab */
		{
			print_error(39, line_num);/*Prints no space should be between thelabel name to '(' */
			return 1;
		}
		/* Check if the line contains a right parenthesis */
		if(!strchr(line,')'))
		{
			print_error(27, line_num);
			return 1;
		}
		else 
		{
			/* Check if the line contains a comma */
			if(!strchr(line,','))
			{
				print_error(7, line_num);
				return 1;
			}
		}
	}
	else/* If the line does not contain a left parenthesis */
	{
		/* Check if the line contains a right parenthesis */
		if(strchr(line,')'))
		{
			print_error(28, line_num);
			return 1;
		}
		/* Check if the line contains a comma */
		if(strchr(line,','))
		{
			print_error(29, line_num);
			return 1;
		}
		else
		{
			print_error(16, line_num);
			return 1;
		}		
	}
	return 0;/* If the syntax is valid, return 0 */
}


int valid_brackets( char * copy_line, int line_num)
{
	int count_opening_brackets=0;
	int count_closing_brackets=0;
	int i=0;
	/* Loop through each character in the input line */	
	while(copy_line[i]!= '\0')
	{
		i++;
		/* Count the number of opening brackets */
		if(copy_line[i]== '(')
		{
			count_opening_brackets++;
		}
		/* Count the number of closing brackets */
		else if(copy_line[i]== ')')
		{
			count_closing_brackets++;
		}
	}
	/* If the number of each bracket is greater than 1, print an error message and return 1 */
	if((count_opening_brackets>1) || (count_closing_brackets>1))
	{
		print_error(30, line_num);
		return 1;
	}
	return 0;/*If the number of brackets is equal to 1, return 0 */
}


int valid_comma(int case_num, char * copy_line, char *operand, int line_num)
{
	char *p;
	int count=0;/*A variable to count the number of commas appears in the line*/
	int i;
	switch(case_num) 
	{
		case 1:

			while(copy_line[i]!= '\0')/*A loop to find the number of commas appear in the line*/
			{
				i++;
				if(copy_line[i]== ',')
				{
					count++;
				}
			}
			if(count>1)/*If there is more than one comma*/
			{
				print_error(8, line_num);
				return 1;
			}
			else if(count==1)/*If there is no comma*/
			{
				print_error(7, line_num);
				return 1;
			}
			else/*If exactly one comma was found*/
			{
				/*Checks that the comma appears between the operands*/
				p=strstr(copy_line,operand);
				p+=strlen(operand);
				while(isspace(*p) && (*p != '\0'))	
				{
					p++;
				}
				if(*p!=',')/*If the comma isnt between the operands*/
				{
					print_error(11, line_num);
					return 1;
				}
			}

			break;
		
		case 2:
			while(copy_line[i]!= '\0')/*A loop to find the number of commas appear in the line*/
			{
				i++;
				if(copy_line[i]== ',')
				{
					count++;
				}
			}
			if(count!=0)/*If a comma was found, prints an error*/
			{
				print_error(8, line_num);
				return 1;
			}
			
			break;
	
		case 3:
			while(copy_line[i]!= '\0')/*A loop to find the number of commas appear in the line*/
			{
				i++;
				if(copy_line[i]== ',')
				{
					count++;
				}
			}
			if(operand == NULL)/*if the instruction includes parameters*/
			{
				if(count!=0)/*If a comma was found, prints an error*/
				{
					print_error(8, line_num);
					return 1;
				}
			}
			else/*if the instruction doesnt include parameters*/
			{
				
				if(count>1)/*If there is more than one comma*/
				{
					print_error(8, line_num);
					return 1;
				}
				else if(count=0)/*If there is no comma*/
				{
					print_error(7, line_num);
					return 1;
				}
				else/*If exactly one comma was found*/ 
				{
					/*Checks that the comma appears between the operands*/				
					p=strstr(copy_line,operand);
					p+=strlen(operand);
					while(isspace(*p) && (*p != '\0'))	
					{
						p++;
					}
					if(*p!=',')/*If the comma isnt between the operands*/
					{
						print_error(11, line_num);
						return 1;
					}
				}

			}
		
			break;

		case 4:
			while(copy_line[i]!= '\0')/*A loop to find the number of commas appear in the line*/
			{
				i++;
				if(copy_line[i]== ',')
				{
					count++;
				}
			}
			if(count!=0)/*If a comma was found, prints an error*/
			{
				print_error(8, line_num);
				return 1;
			}
			
			break;	
	}
	return 0;		
}

void check_data_continuation(char *word, char *line, int line_num) 
{
    	int  num;/* holds the integer value of the parameter being checked*/
    	char *p;/* pointer to current position in the line*/
	int isFirstNum;/* a flag to indicate if the current parameter is the first one*/
	int count_comma;/*counts the number of commas encountered*/
   	p = strstr(line, word); /* find the position of the word .data */
	p += strlen(word);/* move p to the end of the word .data*/   
  	 while (*p != '\0' && isspace(*p)) /* skip spaces after the word .data */ 
	{
       		p++;
    	}
   
        if (*p == '\0') /* no parameters was found after .data*/
	{ 
            print_error(20, line_num);
        }
        /* check that the parameters are valid integers */
        isFirstNum = 1;
        while (*p != '\0') 
	{   
                if (!isdigit(*p) && *p != '-' && *p != '+') /* non-integer character found*/
		{
		        if (isFirstNum && *p == ',') /* comma before first parameter*/
			{
		            print_error(8, line_num);
				p++;
		            
		        }
			else if(*p != ',')/* non-comma non-integer character found*/
			{	
				print_error(37, line_num);
				p++;
			}
                }

		if (*p == '.') /* check for decimal point (not allowed)*/
		{
			print_error(38, line_num);	 	    
		}
		/* convert parameter to integer and check for valid range*/
		num = strtol(p, &p, 10);
		if (num > 8191 || num < -8192) 
		{
       			 print_error(34, line_num);    	
		}
   		while (*p != '\0' && isspace(*p)) /* skip spaces after the parameter*/
		{
       			p++;
   		}
		if (*p == ',')/* check for comma after parameter*/ 
		{
			p++;
			count_comma++;
			while (*p != '\0' && isspace(*p)) 
			{
			    p++;
		
			}
			if (*p == ',') /* check for 2 consecutive commas */
			{ 
				count_comma++;
				if(count_comma==2)
				{
			   		 print_error(8, line_num);
				}
           
        		}
			else 
			{
				count_comma=0;
			}

			if (*p == '\0') /* no more parameters after comma*/
			{
			    print_error(20, line_num);
			   
			}	
		}
		isFirstNum = 0;
	}/*end of while loop*/  
}


void check_string(char* word, char* line, int line_num)
{
	char* str;
	char* end;/*point to the closing quotation mark of the string to be checked*/
   	str = strstr(line,word); /* find the position of the word .string */ 
	str+=strlen(word);/* move str to the end of the word .string*/   
    
	/*skip whitespace between ".string" and opening quotation mark*/
	while (isspace(*str))
		str++;
    
	/*check if the string starts with a quotation mark*/
	if (*str != '\"')
	{
		print_error(32, line_num);
		    return;
      
	}
    
	/*find the closing quotation mark*/
	end = str + 1;
	while (*end != '\0' && *end != '\"')
     	   	end++;
    
	/*check if the string ends with a quotation mark*/
	if (*end != '\"')
	{
      		print_error(33, line_num);
	   	return;
        
	}
	/* skip whitespace after the closing quotation mark */
	while (*(end+1) != '\0' && isspace(*(end+1)))
	    	end++;

  	  /* check if there are no more characters after the closing quotation mark */
	if (*(end+1) != '\0' && !isspace(*(end+1)))
	{
	    	print_error(35, line_num);
	}
}


int extern_and_entry_symbol_validation(char *symbol, int line_num)
{
    int len = strlen(symbol);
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
        if (strcmp(symbol, forbidden_words[j]) == 0) 
        {
		    /* If the string matches a forbidden word, report an error and return 0*/
                    print_error(22, line_num);
		    return 0;
                   
        }
    }
    /* Check if first character is alphabetic*/
    if (!isalpha(symbol[i]))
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
	   
	    /* If we encounter a non-alphanumeric character, it's not a symbol*/
	    if (!isalnum(symbol[i]))
	    {
	    	return 0;
	    }

	    i++;
    }
    return 1;
}




