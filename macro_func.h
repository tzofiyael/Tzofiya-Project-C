#define MAX_LINE_LEN 81
#define MAX_MACRO_LEN 1024
 #define MACRO_FILE_END ".am"
/* -------------------- */

/*macros table*/
typedef struct {
    char name[MAX_MACRO_LEN];
    char commands[MAX_MACRO_LEN];
} Macro;

/* ------ functions --------*/

/*
	The process_macros function calls all functions related to macros.
	This function reads macros from a file, validates their syntax, and removes them
	from the input file if they are valid and replace their declaration with their commands. 
	The function takes the name of the input file and a pointer to a FILE object as inputs.
	If errors were found, no file was output after exiting the macro. 
	It returns 1 if the operation was successful, and 0 otherwise.
	@param file_name the original name of the input file.
	@param infile a pointer to a FILE object representing the input file.
	@return 1 if the operation was successful, 0 otherwise.
*/
int process_macros(char * file_name, FILE *infile);

/*
	The function goes through the file line by line.
	When it finds a macro definition it stores the macro name and the commands that follow it in an array of Macro structure.
	If there is a missing macro name, an error is reported and the function continues to read the next line.
	If there are errors during the reading process, the number of errors is incremented.
	@param infile Pointer to the input file to read the macros from.
	@param macros Pointer to an array of Macro structs.
	@param num_macros Pointer to the number of macros stored in the array.
	@param num_errors Pointer to the number of errors encountered during macro reading.
	@return int The number of macros read and stored in the array.
*/
int read_macros(FILE *infile, Macro **macros, int *num_macros, int *num_errors);

/*
	This function removes the macro definitions from a given input file and saves the modified file to a temporary file with an extension ".am". 
	It then calls another function "replace_macros" to replace the macro calls with their respective commands and save the final output file.
	@param file_name: A string representing the original name of the input file.
	@param infile: A pointer to a file stream that points to the input file.
	@param macros: An array of Macro structures that contains the details of all the macro definitions.
	@param num_macros: An integer representing the total number of macro definitions in the input file.
*/
void remove_macros(char * file_name, FILE* infile, Macro *macros, int num_macros);

/*
	The replace_macros function reads a file containing the code without macros definitions and replaces any macro names in the code with their respective 		commands. 
	It then writes the modified code to the same file that was created in the remove_macros function.
	@param file_name: name of the input file to be read (the file name with .am ending)
	@param infile: pointer to the input file to be read (the file name with .am ending)
	@param macros: pointer to an array of Macro structures containing macro names and their commands
	@param num_macros: number of macros present in the array
*/
void replace_macros(char * file_name, FILE *infile, Macro *macros, int num_macros);

/*
	The valid_macros function validates macro definitions in an assembly file.
	This function takes a pointer to a file containing assembly code, an array of Macro structures representing macro
	definitions, and the number of macros in the array as arguments. It reads through the file line by line, looking for
	macro definitions, checking that they are defined correctly, and looking for macro calls to ensure that they are
	defined before they are used.
	@param infile: a pointer to a FILE object representing the input assembly file
	@param macros: an array of Macro structures representing the macro definitions
	@param num_macros: an integer representing the number of macros in the macros array
	@return An integer representing the number of errors found during validation.
*/
int valid_macros(FILE *infile, Macro *macros, int num_macros) ;



