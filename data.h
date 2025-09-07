/* ------ functions --------*/

/*
	The function is responsible for a line that is a prompt line of type .string.
	The  function calls within it to a function that check for validation of the line.
	In case everything is fine, the function converts to binary each of the characters that appear in dashes after the prompt word.
	The function also
	updates the DC and L values accordingly.
	@param word: A pointer representing the current prompt .string.
	@param line: A pointer to a character array representing the current input line being processed.
	@param copy_line: A pointer to a character array representing a copy of the current input line being processed.
	@param DC: An integer representing the current Directive sentences(data\string) counter.
	@param L: An integer representing the current length of the machine code (that was added) in words.
	@param line_num: An integer representing the current line number.
	@return DC: The updated value of the binary words of Directive sentences
*/
int if_word_is_string(char *word,char *line,char *copy_line ,int DC ,int L , int line_num);

/*
	This function processes a line of input that contains a DATA directive. 
	The  function calls within it to a function that check for validation of the line.
	In case everything is fine, 
	It converts each number (that is separated in a comma) to binary and updates the value of L and the data counter (DC) accordingly.
	@param word: A pointer representing the current prompt .data.
	@param line: A pointer to a character array representing the current input line being processed.
	@param copy_line: A pointer to a character array representing a copy of the current input line being processed.
	@param DC: An integer representing the current Directive sentences(data\string) counter.
	@param L: An integer representing the current length of the machine code(that was added) in words.
	@param line_num: An integer representing the current line number.
	@return DC: The updated value of the binary words of Directive sentences
*/
int if_word_is_data(char *word,char *line,char *copy_line ,int DC ,int L, int line_num);

/*
	This function processes a line of input that contains a EXTERN directive. 
	The purpose of this function is to validate the syntax of an entry directive and ensure that it is properly formatted.
	The  function calls within it to a function that check for validation of the symbol that appears after the prompt word.
	In case everything is fine, the function adds the symbol that appears after the extern promot to the symbol table with its value set to 0 and its type set 		to external. 
	In addition, if the input line contains additional words after the symbol, an error is printed.
	@param word A pointer representing the current prompt .extern.
	@param line_num The line number of the current line being parsed.
*/
void if_word_is_extern(char *word,int line_num);

/*
	This function processes a line of input that contains a ENTRY directive. 
	The  function calls within it to a function that check for validation of the symbol that appears after the prompt word.
	The function checks if the symbol that appears after the prompt word is correct, if additional characters appear after the symbol name or if a symbol name 
	@param word A pointer representing the current prompt .extern.
	@param line_num The line number of the current line being parsed.
*/
void if_word_is_entry(char *word,int line_num);

