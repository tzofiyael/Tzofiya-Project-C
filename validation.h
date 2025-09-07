/* ------ functions --------*/
/*
	The isValidOperand function checks if an operand is a valid register, immediate, or label name.
	For an immediate operand the function akso checks if  the decimal integer is within the range of -2048 to 2047.
	(The function is not relevant for the operands of the DATA instruction)
	@param operand The operand to check.
	@param label_names An array of label names.
	@param count_label_names The number of label names in the label_names array.
	@param line_num The line number where the operand is located.
	@return 1 if the operand is a valid register, immediate, or label name, otherwise 0.
*/
int isValidOperand(char* operand, char** label_names, int count_label_names,int line_num);

/*
	The validation_case_3 function is responsible for the validatation of the syntax of the third case instruction.
	The function checks the correctness of the appearance of the operands - meaning that there is indeed a closing and closing parenthesis and a comma between 		them.
	(Of course, the function is called only when it is a case 3 instruction that includes parameters.)
	@param line: A pointer to a character array representing the current input line being processed.
	@param line_num: An integer representing the current line number.
	@return 0 if there are no errors.
	@return 1 if there are errors, which mean the line isnt valid.
*/
int validation_case_3(char *line, int line_num);

/*
	The valid_brackets function validates the number of brackets in the input line.
	This function takes a line of assembly code as input and validates if there is only one pair of brackets in the line. 
	The function counts the number of opening and closing brackets in the input line and -
	If the number of brackets is greater than 1, the function prints an error message and returns 1. 
	If the number of brackets is equal to 1, the function returns 0.
	@param copy_line: A pointer to a character array representing a copy of the current input line being validate.
	@param line_num: An integer representing the current line number.
	@return 1 if there is more than one pair of brackets, otherwise 0.
*/
int valid_brackets( char * copy_line, int line_num);

/*
	The valid_comma function checks the validity of the comma in a given line of code for each group of instructions accordingly.
	(The cases are listed in the code.c file for the named function "get_action_case", where it is detailed what each case represents)
	For case 1: The function checks for the usage of a single comma in a line of code containing two operands. 
	For case 2: The function checks for the absence of a comma in a line of code that does contains only an one operand.
	For case 3: The function checks for the correct usage of a comma in a line of code containing an optional operand. 
		    If the operand is not present, the function behaves similarly to Case 2. If the operand is present, the function behaves similarly to Case 1. 
	For case 4: The function checks for the absence of a comma in a line of code that doestn contain any operand.
	@param case_num: an integer indicating the case being checked (1-4)
	@param copy_line: A pointer to a character array representing a copy of the current input line being validate.
	@param operand: A string containing the operand being checked (optional)
	@param line_num: An integer representing the current line number.
	@return returns 1 if an error is found in the comma usage, otherwise returns 0
*/
int valid_comma(int case_num, char * copy_line, char *operand, int line_num);

/*
	This function checks for validation for the data prompt line.
	The function checks that at least one parameter appears after the command word.
	The function checks if the displayed parameters are valid.
	If a comma appears between each parameter.
	If there are too many commas or if there are no commas.
	If any error is found, it calls the print_error() function with the appropriate error code and line number.
	@param word a string representing the word .data.
	@param line a pointer to a character array representing the current input line being validate.
	@param line_num an integer representing the line number in the input file
*/
void check_data_continuation(char *word, char *line, int line_num);

/*
	This function check_string checks if a given line contains a valid string literal following the .string directive.
	The function checks that after the command word .string a string of characters appears within quotation marks and that no additional characters appear after 		the quotation marks.
	@param word: a pointer to the string literal ".string" that is searched for in the line.
	@param line: a pointer to the start of the line being checked.
	@param line_num: an integer representing the line number being checked.
*/
void check_string(char * word, char *line, int line_num);

/*
	This function is responsible for validating whether a symbol is valid according to the rules of the assembly language being used.
	@param symbol a string representing of the symbol name.
	@param line_num an integer representing the line number in the input file.
	@return 1 if the symbol is valid and 0 if it is not.
*/
int extern_and_entry_symbol_validation(char *symbol ,int line_num);

