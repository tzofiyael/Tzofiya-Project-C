/* ------ functions --------*/

/*
	This file contains the implementation of the first pass of the assembler.
	The first pass reads the source code file and extracts all the labels and their values and saves them in the symbol table.
	It also calculates the value of the data symbols and saves them in the data image array.
	Finally, it converts the instructions to binary and saves them in the code image array.
	@param ifp A pointer to the source code file (After retirement from macros.).
	@return The number of errors encountered during the first pass.
*/
int first_pass(FILE *fp);

/*
	This function processes case 1 instructions and converts them to binary code.
	The function also takes care of checking the integrity of the line, which also includes the integrity of the addressing method for the operands according to 		the 1st instruction group and the instruction name.
	@param line_num The line number of the instruction in the file.
	@param IC The current instruction counter value.
	@param word The instruction name.
	@param copy_line: A pointer to a character array representing a copy of the current input line being processed.
	@param label_names An array of all label names.
	@param count_label_names The number of label names.
	@return The updated instruction counter value.
*/
int first_run_case_1 (int line_num, int IC,char *word,char *copy_line,char **label_names,int count_label_names);

/*
	The first_run_case_2 function processes case 2 instructions and converts them to binary code.
	The function also takes care of checking the integrity of the line, which also includes the integrity of the addressing method for the operands according to 		the 2nd instruction group and the instruction name.
	In conclusion, the function processes the input assembly line to check for errors, update the IC, and generate the binary code.
	@param line_num: The line number of the instruction in the file.
	@param IC: The current instruction counter value.
	@param word: The instruction name.
	@param copy_line: A pointer to a character array representing a copy of the current input line being processed.
	@param label_names: An array of all label names.
	@param count_label_names: The number of label names.
	@param L: The length of the generated machine code (for the current instruction) in words.
	@return IC: The updated instruction counter after processing the current instruction.
*/
int first_run_case_2(int line_num, int IC,char *word,char *copy_line,char **label_names,int count_label_names, int L);

/*
	This function processes the case 3 instructions and converts them to binary code.
	The function also takes care of checking the integrity of the line, which also includes the integrity of 
	the label name/ and if there are parameters
	it also checks for valid commas and brackets and the addressing method for the operands according to the 3rd instruction group and the instruction name.
	In conclusion, the function processes the input assembly line to check for errors, update the IC, and generate the binary code.
	@param copy_line: A pointer to a character array representing a copy of the current input line being processed.
	@param line_num: The line number of the instruction in the file.
	@param IC: The current instruction counter value.
	@param word: The instruction name.
	@param label_names: An array of all label names.
	@param count_label_names: The number of label names.
	@return IC: The updated IC value after processing the current line.
*/
int first_run_case_3(char *copy_line, int line_num, int IC, char* word, char** label_names, int count_label_names);

/*
	The first_run_case_4 function processes case 4 instructions and converts them to binary code.
	The function also takes care of checking the integrity of the line, which  includes check to see that no characters or operands appear after the instruction 		name.
	In conclusion, the function processes the input assembly line to check for errors, update the IC, and generate the binary code.
	@param copy_line: A pointer to a character array representing a copy of the current input line being processed.
	@param line_num: The line number of the instruction in the file.
	@param label_names: An array of all label names.
	@param count_label_names: The number of label names.
	@param IC: The current instruction counter value.
	@param L: The length of the generated machine code (for the current instruction) in words.
	@return IC: The updated IC value after processing the current line.
*/
int first_run_case_4(char *copy_line, int line_num, char **label_names, int count_label_names, int IC, int L);

/*
	Extracts label names from the input file and updates the count of label names.
	The label names are stored in an array of strings called label_names. 
	@param ifp A pointer to the input file.
	@param label_names_ptr A pointer to the array of label names.
	@param count_label_names_ptr A pointer to the count of label names.
*/
void extract_label_names(FILE* ifp, char*** label_names_ptr, int* count_label_names_ptr);

/*
	The function converts a decimal integer\char by its ASCI code to binary representation and stores the result in a global array=binary_arr.
	@param n The decimal integer to be converted to binary.
*/
void first_pass_convert_decimal_to_Binary(int n);



