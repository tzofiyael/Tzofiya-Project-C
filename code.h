#define MAX_ACTION_NAME_LEN 5
#define NUM_VALID_ACTIONS 15
#define DEFAULT_VALUE 0

/* -------------  structs ------------------------*/
struct Action {
int code;
char name[MAX_ACTION_NAME_LEN];
};
   
extern struct Action actions[];


/* ------ functions --------*/

/*
	This function accepts a string representing an action name, and returns a character representing the instruction group of the action. 
	The instruction groups are divided according to what is written in the Maman, except for instructions from group two, 
	which we divided into two as written below.
	For the first group of instructions the character 1 is returned, for the second group of instructions that do not include instructions with a jump address 2 
	the character 2 is returned, for the second group of instructions that include instructions with a jump address 2 the character 3 is returned, 
	for the third group of instructions the character 4 is returned. 
	The function checks the input string
	against a list of known operation names, and returns the character that represents the corresponding instruction set.
	If the input string is not a recognized operation name, the function prints an error message and returns
	The null character '\0'.
	@param action_name The string representing the name of the action.
	@param line_num The line number in the input file where the operation name appears.
	@return The instruction group of the action as a character.
  */
char get_action_case(const char* action_name, int line_num);


/*
	The operand_adressing function determines the addressing type of an operand in the assembly code. It takes a string representing the operand as input and 	  returns an integer 
	value indicating the addressing type of the operand.
	@param operand: a string representing the operand in the assembly code.
	@return 0: Immediate addressing.
	@return 1: Direct addressing.
	@return 3: Register addressing.
*/
int operand_adressing(char* operand);

/*
	The Extract_Int_Value_From_Operand function extracts the integer value from an operand, which may be a register or an immediate value.
	@return the integer value from the operand.
*/
int Extract_Int_Value_From_Operand(char* operand);

/*
	The process_case1_to_binary function converts a case 1 instruction (opcode and two operands) into its equivalent machine code
	It generates machine code according to the addressing modes of the operands, and adds it to the binary array.
	For parameters that are labels the function will translate them as 0.
	The function returns the number of translated words.
	@param word The name of the instruction in string format.
	@param operand1 The first operand of the instruction.
	@param operand2 The second operand of the instruction.
	@param line_num The line number of the instruction in the source file.
	@return L The length of the machine code in words (2 or 3).
*/
int process_case1_to_binary(char* word, char* operand1, char* operand2, int line_num);


/*
	The process_case2_to_binary function processes the second type of assembly language instruction (which are'nt including jump address) and generates its 
	corresponding machine code. 
	The function takes in the instruction and its one operand as parameter and returns nothing.
	It generates machine code according to the addressing modes of the operand, and adds it to the binary array.
	For label paramter the function will translate it as 0.
	@param word The instruction name.
	@param operand2 The operand to be converted to binary.
	@param line_num The line number in the assembly file.
*/
void process_case2_to_binary(char* word, char* operand2, int line_num);

/*
	The process_case3_to_binary function processes the second type of assembly language instruction (which includs only jump address instructions) and generates 
	its corresponding machine code. 
	The function distinguishes between a second jump addressing instruction that accepts parameters and instructions that do not accept parameters.
	It generates machine code according to the addressing modes of the operands, and adds it to the binary array.
	For parameters that are labels the function will translate them as 0.
	The function returns the number of translated words.
	@param word the instruction name.
	@param label_operand a label for the operand.
	@param operand1 the source operand.
	@param operand2 the destination operand.
	@param line_num the line number in the input file
	@return the length of the generated machine code in words (L)
*/
int process_case3_to_binary(char* word, char* label_operand, char* operand1, char* operand2, int line_num);

/*
	This function is used to generate machine code for the fourth type of assembly language instruction =instruction statements which do not have any operands. 
	@param word: the instruction name.
	@param line_num: An integer indicating the line number of the instruction statement in the input file
*/
void process_case4_to_binary(char* word, int line_num);

