#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "table.h"
#include "code.h"
#include "data.h"
#include "validation.h"
#include "utils.h"
#include "first_pass.h"


int first_pass(FILE *ifp)
{	
	char * label;
	int IC = 100, DC = 0, L = 0;/* IC - Instruction Counter, DC - Data Counter, L - Binary line length*/
	char line[MAX_LINE_LEN];/* array to store the current line read from the file*/
	char copy_line[MAX_LINE_LEN];/* array to store a copy of the current line for error reporting*/
	int line_num = 0;
	int has_symbol = 0;/* flag indicating whether the current line has a symbol*/
	char *colon;/* pointer to the colon in the label string*/
	char *word;/*pointer to the current word in the line*/ 
	char action_type;/* type of the current instruction(case 1\2\3\4)*/
	char ** label_names = NULL;/*array of label names*/
	int count_label_names=0; /* number of label names in the array*/

	extract_label_names(ifp, &label_names, &count_label_names);/* extract all the label names from the source code file*/
	rewind(ifp);
	while ( fgets(line, MAX_LINE_LEN, ifp) != NULL)
	{
		strcpy(copy_line,line);/* make a copy of the line for error reporting*/
		/*initialize variables for the current line*/
		L=0;
		line_num++;
		has_symbol = 0;
		word = strtok(line, " \t\n");/* get the first word in the line*/
	        if (strlen(line) > MAX_LINE_LEN-1) 
	        {
			    print_error(1,line_num);
	        }
		if (word == NULL || *word == ';')/* check if the line is empty or a comment line */
			continue;

		/* check if the line has a symbol*/
		if (isSymbol(word,line_num))
		{
			has_symbol = 1;
			colon = strchr(word, ':');
			*colon = '\0';
			label = word;
			word = strtok(NULL, " \t\n");
			if(word==NULL)/* Checking that a word appears after the symbol (which is supposed to be a guidance or an instruction)*/
			{
				print_error(36,line_num);
				continue;
			}
		}
		/* check the type of the instruction and process it accordingly*/
		if (strcmp(word, ".data") == 0 || strcmp(word, ".string") == 0)
		{
			if(has_symbol)/*if the line has a symbol*/
				insert_symbol_to_symbol_table(label, DC , 1,line_num);
			if (strcmp(word, ".data") == 0)
			{
				DC = if_word_is_data(word, line, copy_line , DC , L, line_num);	/*check for valid instruction, if so, converts the numbers to 													binary*/
			}
			else
			{
				DC = if_word_is_string(word, line, copy_line , DC , L , line_num);/*check for valid instruction, if so, converts the string to 													binary*/
			}
			
		}

		else if (strcmp(word, ".extern") == 0)
		{
			 if_word_is_extern(word, line_num);/*check for the symbol validation and if so, insert to symbol table as EXTERNAL*/			
		}
		else if (strcmp(word, ".entry") == 0)
		{
			if_word_is_entry(word, line_num);/*check for the symbol validation and that the symbol name isnt missing*/
		}
		else if (get_action_case(word,line_num) != '\0')/*If word is an instruction command*/
		{
			if (has_symbol)/*if the line has a symbol*/
				insert_symbol_to_symbol_table(label, IC, 0,line_num);
			action_type = get_action_case(word,line_num);/*Gets the instruction group number according to the function documentation get_action_case*/

			switch (action_type) 
			{
				    case '1':
						IC = first_run_case_1 (line_num, IC,word,copy_line, label_names,count_label_names);
						break;
				    case '2':
						IC = first_run_case_2 (line_num, IC,word,copy_line, label_names,count_label_names, L);
						
						break;
				    case '3':
						IC = first_run_case_3(copy_line, line_num, IC,  word,  label_names, count_label_names);
							
						break;
				    case '4':
						IC = first_run_case_4(copy_line, line_num, label_names, count_label_names, IC, L);
						
						process_case4_to_binary(word, line_num);
						break;


			}/*end of switch*/
		}

	}/*end of while loop*/
	free(label_names);/*frees the memory allocated to label_names*/
	increase_data_symbols_value_by_IC(IC);/*updates the value of each data symbol in the symbol table by adding the instruction counter (IC) value to it*/
	sort_symbol_table_by_value();/*sorts the symbol table based on the values of the symbols.*/
	
	return count_error;/*returns the number of errors encountered during the first pass.*/
}/*end of func first_pass*/

int first_run_case_1 (int line_num, int IC,char *word,char *copy_line,char **label_names,int count_label_names )
{
	char *operand1;/*First operand of the instruction.*/
	char *operand2;/* Second operand of the instruction.*/
	/* Get the first and second operands.*/
	operand1 = strtok(NULL, ", \t\n");			
	operand2 = strtok(NULL, ", \t\n");
	/* Check if both operands are present.*/
	if (operand1 == NULL || operand2 == NULL) 
	{
		print_error(17, line_num);/*Print error if one of the operands is missing.*/
							
	}
	/* Check if both operands are valid.*/
	if (!isValidOperand(operand1,label_names,count_label_names,line_num) || !isValidOperand(operand2,label_names, count_label_names,line_num)) 
	{
		print_error(18, line_num);
	}
	/* Check if the comma between the operands is valid.*/
	if(!valid_comma(1, copy_line,operand1,line_num))
	{
		if(strtok(NULL,"\n")!=NULL)
			print_error(19, line_num);
	}
	/* Check if the instruction is "lea".*/
	if(!strcmp("lea",word))
	{
		if(operand_adressing(operand1)!=1)
		print_error(9, line_num);						
	}
	/* Check if the instruction is not "cmp".*/
	if(strcmp("cmp",word))
	{
		if(operand_adressing(operand2)==0)/*For instructions of type 1 (except cmp), the target operand must not be from an immediate address method*/
			print_error(6, line_num);
								
	}
	/* Convert the instruction to binary and update the instruction counter.*/					
	IC += process_case1_to_binary(word, operand1, operand2, line_num);
	return IC;
}

int first_run_case_2(int line_num, int IC,char *word,char *copy_line,char **label_names,int count_label_names, int L)
{
	char *operand1;/*instrucion type 2 doesnt get source operand*/
	char *operand2;
	operand2 = strtok(NULL, ", \t\n");
	if(!valid_comma(2, copy_line,operand2,line_num))/*check for validation of all commas in the line*/
	{
		if(strtok(NULL,"\n")!=NULL)
			print_error(19, line_num);
	}
	operand1 = strtok(NULL, ", \t\n");
			
	if(operand1 != NULL && isValidOperand(operand1,label_names, count_label_names,line_num) != 0)/*if there is another operand*/
	{
		print_error(25, line_num);/*prints this instrucion isnt suppose to get source operand*/
							
	}
	else if(operand1 != NULL && isValidOperand(operand1,label_names, count_label_names,line_num) == 0)/*cheak for additional characters after the operand*/
		print_error(19, line_num);
						
	if (operand2 == NULL)/*missing operand after instrucion name*/ 
	{
		print_error(17, line_num);
							
	}

	if (!isValidOperand(operand2,label_names, count_label_names,line_num))/*if the operand isnt valid*/
	{
		print_error(18, line_num);
	}
						
	if(strcmp("prn",word))
	{
		if(operand_adressing(operand2)==0)/*Immediate addressing method is prohibited for prn*/
			print_error(6, line_num);
							
	}
	L = 2;
	IC += L;/* update the instruction counter*/
	process_case2_to_binary(word, operand2, line_num);/* Convert the instruction to binary.*/
	return IC;
}


int first_run_case_3(char* copy_line, int line_num, int IC, char* word, char** label_names, int count_label_names)
{

	char* label_operand;
	char* operand1;
  	char* operand2;
	int check = 0;
	int i;
	/* extract label operand and validate it*/
	label_operand = strtok(NULL, " (\t\n");
	if(label_operand == NULL)
	{
		print_error(23, line_num);
		return IC;
	}
	removeSpaces(label_operand);
	check = 0;
	for (i = 0; i < count_label_names; i++)
	{
		if (strcmp(label_operand, label_names[i]) == 0)
		{
			check = 1;
			break;
		}
	}

	if(check ==0)
	{
		print_error(13, line_num);
		return IC;
	}
	/* extract operand 1 and perform validation checks*/
	operand1 = strtok(NULL, ",");							
	if(operand1 != NULL)
	{

		if(valid_comma(3, copy_line,operand1,line_num)!=0)/*check if all commas are valid*/
			return IC;
							
		if(valid_brackets(copy_line,line_num)!=0)/*check if all brackets are valid*/
			return IC;
					
		if(validation_case_3(copy_line,line_num)==0)/*check that there is '(', ')', ',' accordingly*/
		{
			trim(operand1);/*erase leading and endinf spaces from operand 1*/
			operand2 = strtok(NULL, " )\t\n");
			if(operand2==NULL)/*missing opearnd 2*/
			{
				print_error(17, line_num);
			}
								
			if (isValidOperand(operand1,label_names, count_label_names, line_num) ==0 || (operand2 != NULL && isValidOperand(operand2,label_names, 					count_label_names, line_num)==0))/*if one of the operand isnt valid*/
			{

				if(!strcmp(operand1,"(") || ((!strcmp(operand1," ")) || (!strcmp(operand1,"\t"))))/*if one of the operand equals to "\t  ("*/
				{ 
					return IC;
								  
				}
				else if(!strcmp(operand2,","))/*if one of the operand equals to ","*/
				{
					operand2 = strtok(NULL, " )\t\n");/*check the foloowing word*/
					if(operand2==NULL)/*missing operand*/
					{
						print_error(17, line_num);
						return IC;
					}				
				}
				else if(*operand2 == ',') 
				{
					operand2 = operand2 + 1;
									
				}

				else 
				{

					print_error(18, line_num);
					return IC;
				}

			}
			else 
			{
				IC += process_case3_to_binary(word, label_operand, operand1, operand2, line_num);/*convert to binary for instruction with operands*/
			}
		}

	}
	else 	
	{
		IC += process_case3_to_binary(word, label_operand, NULL, NULL, line_num);/*convert to binary for instruction without operands*/
	}					
	return IC;
}



int first_run_case_4(char *copy_line, int line_num, char **label_names, int count_label_names, int IC, int L)
{
	char *operand1;
	operand1 = strtok(NULL, ", \t\n");
	valid_comma(4, copy_line,NULL, line_num);/*check if the comma is valid or not for this operation*/
	if(operand1 == NULL)/* no operands after the opcode*/
		L+=1;
	else if(operand1 != NULL && isValidOperand(operand1,label_names, count_label_names,line_num) != 0)/*check if the operand is a valid number or label name*/
		print_error(24, line_num);/*prints no operand should come after the opcode*/
	else if(operand1 != NULL && isValidOperand(operand1,label_names, count_label_names,line_num) == 0)/*check if the operand is a label name or not*/
		print_error(26, line_num);/*no additional character should be */
	if(operand1 != NULL && isValidOperand(operand1,label_names, count_label_names,line_num) != 0 && strtok(NULL, ", \t\n"))
		print_error(26, line_num);
	IC += L; /*increment the Instruction Counter by the length of the current command*/
	return IC;  
}


void extract_label_names(FILE* ifp, char*** label_names_ptr, int* count_label_names_ptr) 
{
    char line[MAX_LINE_LEN];/*A buffer to store a line of text read from the file.*/
    int line_num = 0;
    char** label_names = NULL;/*An array to store the extracted label names.*/
    int count_label_names = 0;/* The number of extracted label names.*/
    int i;
    char* t;/* A temporary pointer to a string.*/
    /* Allocate memory for the initial symbol table.*/
    label_names = (char**) malloc(INITIAL_SYMBOL_TABLE_SIZE * sizeof(char*));
    /* Read each line of text from the file and extract label names.*/   
    while (fgets(line, sizeof(line), ifp) != NULL) 
    {
        char* s = strtok(line, " \t\n");/*Tokenize the line using spaces, tabs, and newlines as */
        if (s != NULL) 
	{
	    /*If the first token is a symbol, store it in the symbol table.*/
            label_names[count_label_names] = (char*) malloc((strlen(s) + 1) * sizeof(char));/*Allocate memory for the symbol name.*/
            if (s && isSymbol(s,line_num))/*Check if the token is a valid symbol.*/ 
	    {
                int len = strlen(s);
                strcpy(label_names[count_label_names], s);/*Copy the symbol name to the symbol table.*/
                label_names[count_label_names][len-1] = '\0';/* Remove the colon from the end of the symbol name.*/
                count_label_names++;/* Increment the number of symbols in the symbol table.*/
                /*If the symbol table is full, double its size.*/
                if (count_label_names >= INITIAL_SYMBOL_TABLE_SIZE) 
		{
                    char** new_label_names = (char**) realloc(label_names, count_label_names * 2 * sizeof(char*));/*Allocate memory for the new symbol table.*/
                    if (new_label_names == NULL) /*Check if memory allocation was successful.*/
		    {
                        for (i = 0; i < count_label_names; i++) 
			{
                            free(label_names[i]);/*Free the memory for each symbol name in the symbol table.*/
                        }
                        free(label_names);/*Free the memory for the old symbol table.*/
                        print_error(21,line_num);
                        return;
                    }
                    label_names = new_label_names;/*Update the symbol table pointer to point to the new symbol table.*/
                }
	    }
	    /*If the first token is ".extern", store the following token as an external symbol.*/
            else if (strcmp(s, ".extern") == 0) 
	    {
                t = strtok(NULL, " \t\n");/*Tokenize the next token after ".extern".*/
                if (t != NULL) 
		{
                    label_names[count_label_names] = (char*) malloc((strlen(t) + 1) * sizeof(char));/*Allocate memory for the external symbol name.*/
                    strcpy(label_names[count_label_names], t);/*Copy the external symbol name to the symbol table.*/
                    count_label_names++;/*Increment the number of symbols in the symbol table.*/
                    /*If the number of label names is about to exceed the size of the current symbol*/
                    if (count_label_names >= INITIAL_SYMBOL_TABLE_SIZE) 
		    {
                        char** new_label_names = (char**) realloc(label_names, count_label_names * 2 * sizeof(char*));
			/* If realloc fails, free the memory allocated so far and print an error message */
                        if (new_label_names == NULL) 
			{
                            for (i = 0; i < count_label_names; i++) 
			    {
                                free(label_names[i]);
                            }
                            free(label_names);
                            print_error(21,line_num);
                            return;
                        }
                        label_names = new_label_names;
                    }
                }
	    }
        }
       line_num++;
    }
    /* If no external symbols were extracted, free the memory allocated for label_names */
    if (count_label_names == 0) 
    {
        free(label_names);
        label_names = NULL;
    } 
    /* Set the pointers to the external symbol array and its count */  
    *label_names_ptr = label_names;
    *count_label_names_ptr = count_label_names;
}



void first_pass_convert_decimal_to_Binary(int n)
{
    int i;
    int *binary;
    /* Dynamically allocate memory for binary array */
    binary_arr = (int **)realloc(binary_arr, (binary_arr_size + 1) * sizeof(int *));
    binary_arr[binary_arr_size] = (int *)malloc(MAX_BIT * sizeof(int));
    /* Allocate memory for temporary binary array */
    binary = (int *)malloc(MAX_BIT * sizeof(int));
    i = MAX_BIT - 1;
    /* Convert negative number to two's complement representation*/
    if (n < 0)
    {
        n = (1 << MAX_BIT) + n;
    }
    /* Convert decimal to binary representation */
    while (i >= 0)
    {
        binary[i--] = n % 2;
        n /= 2;
    }

    /* Store binary representation in global array*/
    for (i = 0; i < MAX_BIT; i++)
    {
        binary_arr[binary_arr_size][i] = binary[i];
    }

    /* Increment the size of binary_arr to store next binary number */
    binary_arr_size++;
    /* Free the temporary binary array */
    free(binary);
}





