
#ifndef UTILS_H
#define UTILS_H

#define MAX_SYMBOL_NAME_LEN 31
#define MAX_BIT 14

/* -------------------- */

/* -------------- globals definitions--------------*/
extern int **binary_arr;
extern int binary_arr_size;
extern int count_error;


/* ------ functions --------*/

/*
	This function checks if a given string is a valid symbol, which is defined as a string of up to 30 alphanumeric characters, starting with a letter, and 	ending with a colon.
	The function also checks if the string matches any of the forbidden words, and reports an error if it does.
	@param word The string to check.
	@param line_num The line number of the current input file.
	@return 1 if the string is a valid symbol.
	@return 0 if the string is not a valid symbol.
*/
int isSymbol(char *word, int line_num);

/*
	This function checks if a given string represents a valid register.
	If the string consists of exactly two characters, and the first character is 'r' and the second character
	is a digit between 0 and 7 (inclusive), then the function returns the digit as an integer (0 to 7).
	Otherwise, it returns -1 to indicate an invalid register.
	@param str Pointer to a string to be checked for a register.
	@return Integer value of the register if it is valid.
	@return -1 if it is not valid register (or not register at all).
*/
int isRegister(char* str);

/*
	This function removes all spaces and tabs from a given string.
	@param str Pointer to a string from which spaces and tabs are to be removed.
	@note This function modifies the input string.
*/
void removeSpaces(char* str);

/*
	This function trims leading and trailing spaces and tabs from a given string.
	@param str Pointer to a string to be trimmed.
	@note This function modifies the input string.
*/
void trim(char *str);

/*
	The print_error function prints error messages to the standard error output stream (stderr). 
	When printing, the function indicates the number of the line where the error is found.
	@param error_num: A global variable to count the number of errors.
	@param line_number: An integer representing the line number in the source code where the error occurred.
*/
void print_error(int error_num, int line_number);


/*
	Frees the dynamically allocated memory used for binary_arr.
	binary_array is n array that saves all the lines of binary encodings that have been made.
	@param binary_arr A pointer to a 2D array of integers.
	@param binary_arr_size An integer representing the size of binary_arr.
*/
void free_binary_array();
void removeSpacesBinary(char* str);


#endif
