
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "second_pass.h"
#include "utils.h"
#include "table.h"
#include "code.h"
						



void second_pass(FILE *ifp, char * file_name)
{
	int IC = 0, L = 0;/* Initialize instruction counter (IC) and label counter (L)*/
	char line[MAX_LINE_LEN];/*Create an array to store the current line being read*/
	char *word;/*Create a pointer to hold the current word being read from the line*/
	char action_type;/*Create a variable to hold the type of the current action being performed*/
	char copy_line[MAX_LINE_LEN];/* Create an array to hold a copy of the current line*/
	int line_num = 0;/*Create a counter to keep track of the current line number*/
	
rewind(ifp);
	
change_symbol_type_to_entry(ifp);

rewind(ifp);
	while ( fgets(line, MAX_LINE_LEN, ifp) != NULL)/* Read each line in the input file*/
	{
		
		L=0;
		line_num++;/*Increment the line counter*/
		strcpy(copy_line,line);
		word = strtok(line, " \t\n");
		
		if (word == NULL || *word == ';')/*Empty or comment line */
			continue;/* If so, skip to the next line*/

		if (isSymbol(word,line_num))
		{
			word = strtok(NULL, " \t\n");
		}

		if (strcmp(word, ".data") == 0 || strcmp(word, ".string") == 0 || strcmp(word, ".extern") == 0 || strcmp(word, ".entry") == 0)
		{
			continue;/* If so, skip to the next line*/
		}
		else if (get_action_case(word,line_num) != '\0')
		{
			action_type = get_action_case(word,line_num);
			switch (action_type) {


				    case '1':
						IC = second_pass_case_1(IC,file_name);/*Call a function to handle the first type of action*/
            					
						break;
				    case '2':
					
						IC = second_pass_case_2(IC,file_name);/*Call a function to handle the second type of action*/
						break;

				    case '3':
						removeSpacesBinary(line);/* Call a function to remove spaces from the current line*/
						IC = second_pass_case_3(IC,file_name);/*Call a function to handle the third type of action*/
					
						break;
				    case '4':

						L+=1;
						IC += L;
						break;


			}/*end of switch*/
		}

	}/*end of while loop*/

printBinaryArrToFile(IC, file_name);/*prints the ob out file*/

}/*end of func second_pass*/



int second_pass_case_1(int IC, char* file_name)
{
int label_type;
int L=0;

	/*Get the two operands from the line*/
	char *operand1 = strtok(NULL, ", \t\n");
	char *operand2 = strtok(NULL, ", \t\n");
	
	if ((isRegister(operand1)!=(-1)) && (isRegister(operand2)!=(-1)))/*Check if both operands are registers*/
	{
	 	L = 2;
		IC += L;
		return IC;
	}
	else
	{
		/*If at least one operand is not a register, increment IC by 3*/
		L = 3;
		IC += L;
		/*Check the addressing modes of the operands and handle the case accordingly*/
		if((operand_adressing(operand1)==1)&&(operand_adressing(operand2)!=1))
		{
			/*If operand1 is immediate and operand2 is not, print the symbol to the extern/entry file*/
			label_type = print_extern_and_entry_symbols_files(operand1,IC-2,file_name);
			convert_symbol_to_binary(label_type, IC-2 ,operand1);
		}
		else if((operand_adressing(operand1)!=1)&&(operand_adressing(operand2)==1))
		{
			/*If operand2 is immediate and operand1 is not, print the symbol to the extern/entry file*/					
			label_type = print_extern_and_entry_symbols_files(operand2,IC-1,file_name);
			convert_symbol_to_binary(label_type, IC-1 ,operand2);

		}
		else if((operand_adressing(operand1)==1)&&(operand_adressing(operand2)==1))
		{
			/*If both operands are immediate, print both symbols to the extern/entry file*/				
			label_type = print_extern_and_entry_symbols_files(operand1,IC-2,file_name);
			convert_symbol_to_binary(label_type, IC-2 ,operand1);

			label_type = print_extern_and_entry_symbols_files(operand2,IC-1,file_name);
			convert_symbol_to_binary(label_type, IC-1 ,operand2);
		}
		else if((operand_adressing(operand1)!=1)&&(operand_adressing(operand2)!=1))
		{
			return IC;	
								
		}

	}
	return IC;

}


int second_pass_case_2(int IC, char* file_name)
{
	int L;
	int num;
	int label_type;
	char *operand2;	
	operand2 = strtok(NULL, ", \t\n");
	if(operand2==NULL)
	{
		return IC;
	}					
						
	L = 2;
	IC += L;

	if(operand_adressing(operand2)==1)/*immediate addressing*/
	{
		/* If the operand is external or entry, print the corresponding symbol in the appropriate file.*/
		label_type = print_extern_and_entry_symbols_files(operand2,IC-1,file_name);
		if(label_type != 0)
		{
			/*If the label type is not 0, process the instruction further.*/
			if(label_type==1)/*external*/
				second_pass_convert_decimal_to_Binary(1,IC-1);
			if(label_type==2|| label_type==3)/*entry*/
			{
				num = symbol_table[get_symbol_location_by_name(operand2)].value<<2;
				second_pass_convert_decimal_to_Binary((num | 2),IC-1);
			}

		}
	}
	else /*If the addressing mode of the operand is not 1, return the current IC*/
	{
		return IC;
	}
	return IC;	
							
}



int second_pass_case_3(int IC, char* file_name)
{
	/* Declare and initialize local variables. */
	int L;
	int label_type;
	char *label_operand;
	char *operand1;	
	char *operand2;	
	/* Get the label, operand1, and operand2 from the input string using the strtok function. */
	label_operand = strtok(NULL, " (\t\n");
	operand1 = strtok(NULL, ", \t");
	operand2 = strtok(NULL, " )\t\n");

	/* If operand1 is NULL, then the instruction gets no parameters. */
	if(operand1 == NULL)
	{
		L=2;
		IC=IC+L;
		/*print the label to the external or entry symbols files with their values using the print_extern_and_entry_symbols_files function.*/
		label_type = print_extern_and_entry_symbols_files(label_operand,IC-1,file_name);
		convert_symbol_to_binary(label_type, IC-1 ,label_operand);
	}					
	else if(operand1 != NULL && operand2 !=NULL)/*If the instruction gets parameters. */
	{


		if(!strcmp(operand2,","))/*if one of the operand equals to ","*/
		{
			operand2 = strtok(NULL, " )\t\n");/*check the foloowing word*/
					
		}
		else if(*operand2 == ',') 
		{
			operand2 = operand2 + 1;
									
		}

		if  ((isRegister(operand1)!=(-1)) && (isRegister(operand2)!=(-1)))/* Check if both operands are registers. */
		{
			L = 3;
			IC+=L;
			label_type = print_extern_and_entry_symbols_files(label_operand,IC-2,file_name);

			convert_symbol_to_binary(label_type, IC-2 ,label_operand);
			return IC;
		}
		else/* If not both operands are registers. */
		{
			L = 4;
			IC+=L;	
			label_type = print_extern_and_entry_symbols_files(label_operand,IC-3,file_name);
			convert_symbol_to_binary(label_type, IC-3 ,label_operand);
							 				
			if((operand_adressing(operand1)==1)&&(operand_adressing(operand2)!=1))/*if the first opearnd is label but the second isnt*/
			{

				label_type = print_extern_and_entry_symbols_files(operand1,IC-2,file_name);
				convert_symbol_to_binary(label_type, IC-2 ,operand1);
			}
			else if((operand_adressing(operand1)!=1)&&(operand_adressing(operand2)==1))/*if the second opearnd is label but the first isnt*/
			{
							
				label_type = print_extern_and_entry_symbols_files(operand2,IC-1,file_name);
				convert_symbol_to_binary(label_type, IC-1 ,operand2);

			}
			if((operand_adressing(operand1)==1)&&(operand_adressing(operand2)==1))/*if both opearnds are labels */
			{

				label_type = print_extern_and_entry_symbols_files(operand1,IC-2,file_name);
				convert_symbol_to_binary(label_type, IC-2 ,operand1);
				label_type = print_extern_and_entry_symbols_files(operand2,IC-1,file_name);
				convert_symbol_to_binary(label_type, IC-1 ,operand2);
			}
			if((operand_adressing(operand1)!=1)&&(operand_adressing(operand2)!=1))/*if both opearnds are not labels */
			{
				return IC;
			}

		}
	}
	return IC;
}



int print_extern_and_entry_symbols_files(char *name, int number, char* file_name) 
{
	FILE *tp;
	FILE *ip;
	int i;
	char * ent_file_name;
	char * ext_file_name = (char *)malloc(sizeof(char) * (strlen(file_name) +1));
	strcpy(ext_file_name, file_name);
	strcat(ext_file_name, ".ext");
	ent_file_name = (char *)malloc(sizeof(char) * (strlen(file_name) +1));
	strcpy(ent_file_name, file_name);
	strcat(ent_file_name, ".ent");
	    i=get_symbol_location_by_name(name);/*get the index of the symbol in the symbol table*/
	    if (symbol_table[i].type == EXTERNAL) /*if the symbol is external*/
	    {
		tp = fopen(ext_file_name, "a");
		if (tp == NULL) {
		    fprintf(stderr, "Error: failed to open ps.ext file\n");/*if the file couldn't be opened, print an error message*/
		    return 0;
		}
		fprintf(tp, "%s %d\n", name, number+100);
		fclose(tp);/*close the ".ext" file*/
		return 1;/* return 1 to indicate that the symbol is external*/
	    }
	    else if (symbol_table[i].type == ENTRY) {
		ip = fopen(ent_file_name, "a");
		if (ip == NULL) {
		    fprintf(stderr, "Error: failed to open ps.ent file\n");/*if the file couldn't be opened, print an error message*/
		    return 0;
		}
		fprintf(ip, "%s %d\n", name, symbol_table[i].value);
		fclose(ip);
		return 2;/* return 2 to indicate that the symbol is entry*/
	    }
	free(ext_file_name);
	free(ent_file_name);

    return 3;/*return 3 to indicate that the symbol is neither external nor entry*/
}



void second_pass_convert_decimal_to_Binary(int n, int row) 
{
    int i;
    int *binary;

    binary = (int *)malloc(MAX_BIT * sizeof(int));/* Allocate memory for binary array */
    i = MAX_BIT - 1;/* Start from the most significant bit and fill in binary array with remainder after dividing by 2 */

    if (n < 0) {
        /* Convert negative number to two's complement representation */
        n = (1 << MAX_BIT) + n;
    }

    while (i >= 0) {
        binary[i--] = n % 2;
        n /= 2;
    }

    /* Store binary representation in global array at specified row */
    for (i = 0; i < MAX_BIT; i++) {
        binary_arr[row][i] = binary[i];
    }

    free(binary);/* Free memory allocated for binary array */
}


void printBinaryArrToFile(int IC,char * file_name) 
{
	int i, j;
	FILE *fp;
	char * object_file_name; 
	object_file_name = (char *)malloc(sizeof(char) * (strlen(file_name) +1));
	strcpy(object_file_name, file_name);
	strcat(object_file_name, ".ob");
	fp = fopen(object_file_name, "w");/*open the object file for writing*/
	if (fp == NULL) 
	{
		fprintf(stderr, "Error: failed to open file ps.ob\n");
		return;
	}

	/* print the header of the object file*/
	fprintf(fp, "Base 10 address\tBase 2 code\n\n");
 
	/*print the starting and ending addresses of the code section*/
	fprintf(fp, "\t%d\t%d\n\n",IC,binary_arr_size-IC);

	/*iterate over the binary array and print its contents*/
	for (i = 0; i < binary_arr_size; i++) 
	{
		fprintf(fp, "%04d\t\t", i+100);

		/*iterate over each bit of the current binary number and print it to the file*/
		for (j = 0; j < MAX_BIT; j++) 
		{
			if (binary_arr[i][j] == 0) 
			{
				fprintf(fp, ".");
			}
			else if (binary_arr[i][j] == 1) 
			{
				fprintf(fp, "/");
			}
			
		}
		fprintf(fp, "\n");
	}
	fclose(fp);/*close the file and free the dynamically allocated memory*/
	free(object_file_name);
}


void convert_symbol_to_binary(int label_type, int IC ,char* label_operand)
{
	int num;
	num = 0;
    if(label_type !=0)
    {
        if(label_type==1)/*external*/
            second_pass_convert_decimal_to_Binary(1,IC);/*The binary representation of an external symbol is 1*/
        if(label_type==2 || label_type==3)/*entry*/
        {
            /*Symbols of this type are indicated by bits 0-1 as 2 and 2-13 is the binary representation of their value in the symbol table.*/
            num = symbol_table[get_symbol_location_by_name(label_operand)].value<<2;
            second_pass_convert_decimal_to_Binary((num | 2),IC);
        }                    
    }
}


