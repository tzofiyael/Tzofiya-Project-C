
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "code.h"
#include "utils.h"
#include "first_pass.h"

struct Action actions[] = {
				{0, "mov"},
				{1, "cmp"},
				{2, "add"},
				{3, "sub"},
				{4, "not"},
				{5, "clr"},
				{6, "lea"},
				{7, "inc"},
				{8, "dec"},
				{9, "jmp"},
				{10, "bne"},
				{11, "red"},
				{12, "prn"},
				{13, "jsr"},
				{14, "rts"},
				{15, "stop"}
			 };

char get_action_case(const char* action_name, int line_num)
{
	if (strcmp(action_name, "lea") == 0 || strcmp(action_name, "sub") == 0 || strcmp(action_name, "add") == 0 || 
	    strcmp(action_name, "cmp") == 0 ||strcmp(action_name, "mov") == 0)
	{
		return '1';
	}
	else if (strcmp(action_name, "not") == 0 || strcmp(action_name, "clr") == 0 || strcmp(action_name, "inc") == 0 ||
	         strcmp(action_name, "dec") == 0 || strcmp(action_name, "red") == 0 || strcmp(action_name, "prn") == 0)
	{
		return '2';
	}
	else if (strcmp(action_name, "jmp") == 0 || strcmp(action_name, "bne") == 0 || strcmp(action_name, "jsr") == 0)
	{
		return '3';
	}
	else if (strcmp(action_name, "rts") == 0 || strcmp(action_name, "stop") == 0)
	{
		return '4';
	}
	 /* If the input action name doesn't match any known opcode group, print an error message and return the null character.*/
	else if(strchr(action_name,','))
	{
		print_error(8, line_num);
		return '\0';
	}
	else
	{
		print_error(4, line_num);
		return '\0';
	}
}


int operand_adressing(char* operand)
{
	if (isRegister(operand)!=(-1))
	{
		return 3; /*Register addressing mode*/
	}
	else if (operand[0] == '#')
	{
		
		return 0;/* Immediate addressing mode*/
	}
	else /*the operand is a label*/
	{

		return 1;
	}

}



int Extract_Int_Value_From_Operand(char* operand)
{
	if (isRegister(operand)!=(-1))
	{
        	return operand[1] - '0'; /*return the digit adjacent to 'r' as an integer*/
	}
	else if (operand[0] == '#')
	{
	    /* Extract the number adjacent to '#' */
	    int num = atoi(operand + 1);

	    /* Call the first_pass_convert_decimal_to_Binary function with the extracted number */
	    return num;
	}
	return 0;
}


int process_case1_to_binary(char* word, char* operand1, char* operand2, int line_num)
{
	int j, opcode, addressing_src, addressing_dest, machine_code, dest, source, L;
	/* Find the index of the instruction in the actions array*/
	for(j=0; j<NUM_VALID_ACTIONS; j++)
	{
		if(strcmp(word,actions[j].name)==0)
			break;
	}

	/* Generate machine code for the instruction statement*/
	opcode = j <<6;/* Generate the opcode (bits 6-9) by shifting the index left by 6 bits*/
	addressing_src = operand_adressing(operand1)<<4;/* Generate the addressing mode of the source operand (bits 4-5)*/
	addressing_dest = operand_adressing(operand2)<<2;/* Generate the addressing mode of the destination operand (bits 2-3)*/
	machine_code = opcode | addressing_src | addressing_dest;/*Combine the opcode and addressing modes into the machine code*/
	first_pass_convert_decimal_to_Binary(machine_code);/*Convert write the machine code to the  binary array*/

	/*Generate machine code for the operands*/
	if ((isRegister(operand1)!=(-1)) && (isRegister(operand2)!=(-1)))/*Check if both operands are registers*/
	{
		/*Generate the machine code for register operands*/
		first_pass_convert_decimal_to_Binary(((Extract_Int_Value_From_Operand(operand1)<<8)|(Extract_Int_Value_From_Operand(operand2)<<2)));
		L = 2;
	}
	else/*If at least one operand is not a register*/
	{
		L = 3;
		/* Check if the source operand is label and the destination operand is not*/
		if((operand_adressing(operand1)==1)&&(operand_adressing(operand2)!=1))
		{
			first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);/*Convert the label as 0 into the binary array*/
			/* Generate the machine code for the destination operand */
			dest=(Extract_Int_Value_From_Operand(operand2)<<2);
			first_pass_convert_decimal_to_Binary(dest);
		}
		/*Check if the destination operand is label and the source operand is not*/
		if((operand_adressing(operand1)!=1)&&(operand_adressing(operand2)==1))
		{
			/*Generate the machine code for the source operand*/					
			if(isRegister(operand1)!=(-1))
			{
				source=(Extract_Int_Value_From_Operand(operand1)<<8);/*Encodes the source operand=register number in bits 8-13*/
				first_pass_convert_decimal_to_Binary(source);
			}
			else
			{
				source=(Extract_Int_Value_From_Operand(operand1)<<2);
				first_pass_convert_decimal_to_Binary(source);
			}
			first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);/*Convert the label=destination operand as 0 into the binary array*/

		}
		if((operand_adressing(operand1)==1)&&(operand_adressing(operand2)==1))/*Check if both operands are labels*/
		{
			/*Convert the labels as 0 into the binary array*/
			first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);
			first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);
		}
		if((operand_adressing(operand1)!=1)&&(operand_adressing(operand2)!=1))/*Check if both operands are not labels*/
		{
			if(isRegister(operand1)!=(-1))/*If the source operand is a register*/
			{
				source=(Extract_Int_Value_From_Operand(operand1)<<8);/*Encodes the source operand=register number in bits 8-13*/
				first_pass_convert_decimal_to_Binary(source);
				dest=(Extract_Int_Value_From_Operand(operand2)<<2);
				first_pass_convert_decimal_to_Binary(dest);
			}
			else
			{
				source=(Extract_Int_Value_From_Operand(operand1)<<2);
				first_pass_convert_decimal_to_Binary(source);
				dest=(Extract_Int_Value_From_Operand(operand2)<<2);
				first_pass_convert_decimal_to_Binary(dest);
			}	
								
		}

	}
	return L;

}




void process_case2_to_binary(char* word, char* operand2, int line_num)
{
	int j, opcode, addressing_dest, machine_code, dest;
	/* Find the index of the instruction in the actions array*/
	for(j=0; j<NUM_VALID_ACTIONS; j++)
	{
		if(strcmp(word,actions[j].name)==0)
			break;
	}

	/* Generate machine code for the instruction statement*/
	opcode = j <<6;/* Generate the opcode (bits 6-9) by shifting the index left by 6 bits*/
	addressing_dest = operand_adressing(operand2)<<2; /* bits 2-3*/
	machine_code = opcode | addressing_dest;/*Combine the opcode and addressing mode into the machine code*/
	first_pass_convert_decimal_to_Binary(machine_code);

	/*Generate machine code for the operands*/
	if(operand_adressing(operand2)!=1)/*If the operand is not label*/
	{
		dest=(Extract_Int_Value_From_Operand(operand2)<<2);
		first_pass_convert_decimal_to_Binary(dest);
	}
	else
	{
		first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);
	}
}




int process_case3_to_binary(char* word, char* label_operand, char* operand1, char* operand2, int line_num)
{
	int j, opcode, addressing_dest, machine_code, dest, source,addressing_parametr1, addressing_parametr2;
	int L =2;
	/* Find the index of the instruction in the actions array*/
	for(j=0; j<NUM_VALID_ACTIONS; j++)
	{
		if(strcmp(word,actions[j].name)==0)
		break;
	}
	/* If the instruction gets operands */
	if(operand1 != NULL)
	{
		/* Calculate the length of the generated machine code */
		if  ((isRegister(operand1)!=(-1)) && (isRegister(operand2)!=(-1)))/*If both operands are registers*/
		{
			L = L + 1;
		}
		else
		{
			L = L + 2;
		}
							
		/* Generate machine code for the instruction statement*/
		opcode = j <<6;/* bits 6-9*/
		addressing_dest = 2<<2;/* Generate the addressing mode in bits 2-3*/
		addressing_parametr1 = operand_adressing(operand1)<<12;/* bits 12-13*/
		addressing_parametr2 = operand_adressing(operand2)<<10;/* bits 10-11*/
		machine_code = addressing_parametr1 | addressing_parametr2 |opcode | addressing_dest;/*Combine it into the machine code*/
		first_pass_convert_decimal_to_Binary(machine_code);
		first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);/*Converts the label into 0*/
		if ((isRegister(operand1)!=(-1)) && (isRegister(operand2)!=(-1)))
		{
			first_pass_convert_decimal_to_Binary(((Extract_Int_Value_From_Operand(operand1)<<8)|(Extract_Int_Value_From_Operand(operand2)<<2)));
		}
	
		else/*If not both operands are registers*/
		{
			/* If the first operand is label addressing and the second operand is not */
			if((operand_adressing(operand1)==1)&&(operand_adressing(operand2)!=1))
			{
				first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);
				dest=(Extract_Int_Value_From_Operand(operand2)<<2);
				first_pass_convert_decimal_to_Binary(dest);
			}
			/* If the first operand is not label addressing and the second operand is */
			if((operand_adressing(operand1)!=1)&&(operand_adressing(operand2)==1))
			{
				/* If the first operand is a register */
				if(isRegister(operand1)!=(-1))
				{
					source=(Extract_Int_Value_From_Operand(operand1)<<8);/*Encodes the source operand=register number in bits 8-13*/
					first_pass_convert_decimal_to_Binary(source);
				}
				else/* If the first operand is not a register */
				{
					source=(Extract_Int_Value_From_Operand(operand1)<<2);
					first_pass_convert_decimal_to_Binary(source);
				}
				first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);

			}
			if((operand_adressing(operand1)==1)&&(operand_adressing(operand2)==1))/*Check if both operands are labels*/
			{
				/*Convert the labels as 0 into the binary array*/
				first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);
				first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);
			}

			if((operand_adressing(operand1)!=1)&&(operand_adressing(operand2)!=1))/*Check if both operands are not labels*/
			{
				if(isRegister(operand1)!=(-1))/* If the first operand is a register */
				{
					source=(Extract_Int_Value_From_Operand(operand1)<<8);/*Encodes the source operand=register number in bits 8-13*/
					first_pass_convert_decimal_to_Binary(source);
					dest=(Extract_Int_Value_From_Operand(operand2)<<2);
					first_pass_convert_decimal_to_Binary(dest);
				}
				else/* If the first operand is not a register */
				{
					source=(Extract_Int_Value_From_Operand(operand1)<<2);
					first_pass_convert_decimal_to_Binary(source);
					dest=(Extract_Int_Value_From_Operand(operand2)<<2);
					first_pass_convert_decimal_to_Binary(dest);
				}	
								
			}

		}


		}
	else/* If the instruction doesnt get operands */
	{
		/* Generate machine code for the instruction statement*/
		opcode = j <<6;/* bits 6-9*/
		addressing_dest = 1<<2;/* bits 2-3*/
		machine_code = opcode | addressing_dest ;
		first_pass_convert_decimal_to_Binary(machine_code);
		first_pass_convert_decimal_to_Binary(DEFAULT_VALUE);/*Converts the label into 0*/
	}
	return L;
}



void process_case4_to_binary(char* word, int line_num)
{
	int j, opcode, machine_code;
	/* Find the index of the instruction in the actions array*/
	for(j=0; j<NUM_VALID_ACTIONS; j++)
	{
		if(strcmp(word,actions[j].name)==0)
			break;
	}
	/* Generate machine code for the instruction statement*/
	opcode = j <<6;/* bits 6-9*/
	machine_code = opcode;
	first_pass_convert_decimal_to_Binary(machine_code);
}


