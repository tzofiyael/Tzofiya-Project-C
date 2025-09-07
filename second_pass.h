#define MAX_BIT 14
#define MAX_LINE_LEN 81

/*
The function is responsible for encoding symbols in the appropriate line in the encoding array.
If the symbol is of type extern, the function sends the value 1 in the appropriate line to the binary conversion function.
If the symbol is of a different type, the function sends the binary conversion function the value of the symbol in the symbol table shifted by 2, since in bit 01 the value 2 will be encoded to binary (showing that the encoding requires repositioning).

@param label_type: an integer that represents the type of symbol (external, entry, or code)
@param IC: an integer that represents the line number where the symbol encoding should be.
@param label_operand: a character pointer that contains the symbol's name to be processed.
*/
void convert_symbol_to_binary(int label_type, int IC ,char* label_operand);

/* 
This function implements the second pass of the assembler process. The function reads through the input file, line by line, and translates each line into its binary representation. This binary representation is then stored in an internal data structure (an array of bits). At the end of the function, the binary representation is printed to a file.

@param FILE *ifp: A pointer to the input file that contains the assembly code to be translated.
@param char *file_name: The name of the output file where the binary representation will be printed.
*/
void second_pass(FILE *ifp,char * file_name);


/*
This function handles the second pass operation for instruction type 1.
It receives the IC (Instruction Counter) value and the file name as arguments,
and returns the updated value of IC after processing this operation.

@param IC - an integer representing the Instruction Counter
@param file_name - a string representing the name of the file being processed

@return int - an integer representing the updated value of the Instruction Counter after processing the operation
*/
int second_pass_case_1(int IC, char* file_name);


/*
This function is part of the second pass of the assembly process and handles instruction type 2. It receives the current instruction counter (IC) and the file name, and updates the instruction counter according to the length of the instruction. It then checks the addressing mode of the second operand and generates the relevant output in the .ob, .ext, and .ent files, if applicable.

@param int IC: The current instruction counter.
@param char* file_name: The name of the input file.

@return int IC: The updated instruction counter.*/
int second_pass_case_2(int IC, char* file_name);

/*
The function second_pass_case_3  handle a particular case of an instruction in the assembly language program. It takes several arguments, including the current instruction counter (IC), the name of the input file (file_name), and a line of the input file (copy_line). The function  parse the line to extract various pieces of information, such as labels and operands, and generates machine code based on this information.

@param IC which is an integer that holds the Instruction Counter.
@param file_name which is a pointer to a string that holds the name of the input file being processed.
@param copy_line which is a pointer to a string that holds the current line being processed.

@return int IC: The updated instruction counter.*/

int second_pass_case_3(int IC, char* file_name);


/*
The function print_extern_and_entry_symbols_files() takes three arguments: a string 'name' representing the name of a symbol, an integer 'number' representing a value to be associated with the symbol, and a string 'file_name' representing the name of a file. The function writes information about the symbol to either a .ext or a .ent file, depending on the type of the symbol.

@param name: a pointer to a string representing the name of a symbol.
@param number: an integer representing the value to be associated with the symbol.
@param file_name: a pointer to a string representing the name of a file.

@return if the symbol is of type EXTERNAL and was written to a .ext file.
@return if the symbol is of type ENTRY and was written to a .ent file.
@return if the symbol is of neither type.
*/
int print_extern_and_entry_symbols_files(char *name, int number,char* file_name);


/*
The function second_pass_convert_decimal_to_Binary() takes two arguments: an integer 'n' representing a decimal number and an integer 'row' representing the row number of a global two-dimensional array. The function converts the decimal number to its binary representation and stores it in the global array at the specified row.

@param n: an integer representing a decimal number to be converted to binary.
@param row: an integer representing the row number in the global array where the binary representation of the decimal number will be stored.
*/
void second_pass_convert_decimal_to_Binary(int n, int row);


/*
This function takes an integer IC and a character pointer file_name as inputs and creates a binary object file with the name "file_name.ob" containing the binary code stored in the global 2D array binary_arr, starting from address IC. The binary code is written in a specific format with the base 10 address and base 2 code separated by a tab character. This function also frees the memory allocated to the object_file_name after it has completed execution.

@param IC: An integer representing the starting address of the binary code to be printed to the file.
@param file_name: A character pointer representing the name of the file to which the binary code should be written.
*/
void printBinaryArrToFile(int IC,char * file_name);

