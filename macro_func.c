#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "macro_func.h"


int process_macros(char * file_name, FILE *infile) 
{
    /* Initialize variables*/
    Macro *macros = NULL;
    int num_macros = 0;
    int num_errors = 0;
    /* Read macros from the input file*/ 
    read_macros(infile, &macros, &num_macros, &num_errors);
 
    if (valid_macros(infile, macros, num_macros) == 0 && num_errors == 0)
    {
		/* Remove macros from the input file*/
		remove_macros(file_name, infile, macros, num_macros);
		/* Free memory and close files*/
		free(macros);
	    	fclose(infile);
	  	return 1;/* Return 1 to indicate success*/
    }  
    /* Free memory and close files*/
    free(macros);
    fclose(infile);
    return 0;  /* Return 0 to indicate failure*/ 
}



int read_macros(FILE *infile, Macro **macros, int *num_macros, int *num_errors)
{
    char line[MAX_LINE_LEN];/* array to store each line of the input file*/
    int i,j=0;/* loop counters*/
    int len;/* length of the current line*/
    char* pos;/* pointer to current position in line*/
    int line_number = 0;/* current line number*/
    rewind(infile);
    i = 0;/* initialize macro command index*/
    while (fgets(line, MAX_LINE_LEN, infile)) /* read each line of the input file*/
    {
	line_number++;
        /* Skip any leading whitespace */
        while (isspace(line[j])) {
            j++;
        }
        
        if (strncmp(line + j, "mcr", 3) == 0) /* check if the line starts with "mcr"*/
	{
	    pos= line + j + 4;/* set pointer to position after "mcr" keyword*/
	    while (*pos != '\0' && isspace(*pos)) /* skip any whitespace between "mcr" keyword and macro name*/
	    {
		 pos++;
	    }
	    if (*pos == '\0') /* check if the macro name is missing*/
	    { 
		 fprintf(stderr, "Error on line %d: Missing macro name\n", line_number);
		 (*num_errors)++;/* increment the error counter*/
		 continue;/* skip to the next line*/
	    }
            (*macros) = realloc(*macros, (*num_macros + 1) * sizeof(Macro));/* allocate memory for a new Macro struct in the array*/
            sscanf(line + j, "mcr %s", (*macros)[*num_macros].name);/* read the macro name from the line*/
            i = 0;/* reset the macro command index*/
            while (fgets(line, MAX_LINE_LEN, infile)) /*read each line of the macro definition*/
	    {
                /* Skip any leading whitespace before checking for endmcr */
                int k = 0;
                while (isspace(line[k])) /* Skip any leading whitespace before checking for endmcr */
		{
                    k++;
                }
                if (strncmp(line + k, "endmcr",6) == 0)/* check if the line starts with "endmcr"*/
                    break;
                len = strlen(line);
                if (len > k) {
                    memmove((*macros)[*num_macros].commands + i, line + k, len - k);/* copy the macro command to the Macro struct*/
                    i += len - k;/* update the macro command index*/
                }
            }
            (*num_macros)++;/* increment the number of macros stored in the array*/
        }
    }
    return *num_macros;/* return the total number of macros stored in the array*/
}


void remove_macros(char * file_name, FILE* infile, Macro *macros, int num_macros)
{
     char line[MAX_LINE_LEN];/* define a character array to store each line read from the input file*/
     int in_macro = 0;/* initialize a flag to indicate whether we are currently inside a macro definition*/
     FILE* tmp_fp; /* declare a file pointer for the temporary output file*/
     strcat(file_name, MACRO_FILE_END);/* append the ".am" extension to the file name to create the temporary file name*/
     tmp_fp = fopen(file_name, "w");/* open the temporary output file for writing*/
     rewind(infile);/* set the file position indicator to the beginning of the input file*/
     while (fgets(line, sizeof(line), infile)) 
     {
         if (strstr(line, "mcr") != NULL) /* if the line contains the "mcr" tag, set the flag to indicate we are in a macro definition*/
	 {
             in_macro = 1;
         }
         if (!in_macro)/* if we are not inside a macro definition, write the line to the temporary output file*/ 
	 {
             fputs(line, tmp_fp);
         }
         if (strstr(line, "endmcr") != NULL) /* if the line contains the "endmcr" tag, set the flag to indicate we are no longer in a macro definition*/
	 {
             in_macro = 0;
         }
     }
      /* close the input and temporary output files*/
      fclose(infile);
      fclose(tmp_fp);
      infile = fopen(file_name, "r");/*open the temporary output file for reading*/
      replace_macros(file_name, infile, macros, num_macros);/* call the replace_macros function to replace macro calls with their expanded versions*/
}


void replace_macros(char * file_name, FILE *infile, Macro *macros, int num_macros)
{
    char *command_pos;/* Pointer to the command sequence of the current macro being processed*/
    char line[MAX_LINE_LEN];/* Buffer for each line of the input file*/
    int i,j;/* Loop counters*/
    FILE *outfile;/* Pointer to a FILE object representing the temporary output file*/
    outfile = fopen("outfile.in", "w");/* Open the temporary output file in write mode*/
    if (outfile == NULL) /* If the output file could not be created, print an error message and exit*/
    {
        fprintf(stderr,"Error: Unable to create temporary file.");
        exit(1);
    }
    rewind(infile);
    while (fgets(line, MAX_LINE_LEN, infile)) 
    {
	int space_count=0;/* Counter for spaces before the macro*/
	int space_count_tab=0;/* Counter for tabs before the macro*/
        int found_macro = 0; /* Flag indicating whether a macro was found in the current line*/
	int t=0;/* Loop counter for spaces and tabs before the macro*/
        char *pos = line;/* Pointer to the current position in the buffer*/
        while (*pos != '\0') /* Iterate over each character in the current line of the buffer*/
	{
            found_macro = 0;/* Reset the flag indicating whether a macro was found*/
            for (i = 0; i < num_macros; i++) /* Iterate over each macro in the array*/
	    {
                int name_len = strlen(macros[i].name);/* Length of the macro name*/
		/* If a macro is found in the current position in the buffer and it is preceded by whitespace or is the first character in the line*/
                if (strncmp(pos, macros[i].name, name_len) == 0 && (pos == line || isspace(*(pos-1)))) 
		{
		            found_macro = 1;/* Set the flag indicating that a macro was found*/
		            command_pos = macros[i].commands;/* Set the pointer to the command sequence of the current macro being processed*/
			    /* Count the number of spaces and tabs before the macro*/
			    while(isspace(line[t]))
		       	    {
		   		if(line[t]=='\t')
					space_count_tab++;

				else if(line[t]==' ')
					space_count++;
				t++;
			    }

		            while (*(command_pos+1) != '\0') /* Iterate over each character in the command sequence of the macro*/
			    {
		                if (*command_pos == '\n')/* If a newline character is encountered in the command sequence*/ 
				{
		                    fputc(*command_pos, outfile);/* Write the newline character to the output file*/
	 			    for ( j = 0; j <space_count_tab; j++) 
				    {
		                        fputc('\t', outfile);
		                    }
		                    for ( j = 0; j <space_count; j++)/* Write the same number of tabs as before the macro to the output file*/ 
				    {
		                        fputc(' ', outfile);
		                    }
		                } 
				else 
				{
		                    if (*command_pos == '\t') /* If a tab character is encountered in the command sequence*/ 
				    {
		                        fputc(' ', outfile);
		                        fputc(' ', outfile);
		                    } 
				    else 
				    {
		                        fputc(*command_pos, outfile);
		                    }
		                }
		                command_pos++;
		            }
		            pos += name_len;
		            break;
                }
            }
            if (!found_macro)/*If we are not inside a macro, copy the line as it is.*/ 
	    {
                fputc(*pos, outfile);
                pos++;
            }
        }
    }
    
    fclose(outfile);
    remove(file_name);
    rename("outfile.in", file_name);
    infile = fopen(file_name, "r");/*open the output file for reading*/
}



int valid_macros(FILE *infile, Macro *macros, int num_macros) 
{
    char line[MAX_LINE_LEN];/* A character array to store a line of input */
    char macro_names[MAX_MACRO_LEN][MAX_MACRO_LEN];/* A 2D character array to store the names of the macros found in the input file */
    int num_macro_names = 0;
    int i,j;
    int in_macro = 0; /* Flag to indicate if we are currently processing a macro definition*/
    int macro_depth = 0; /* Counter to keep track of the current depth of nested macros*/
    int num_errors = 0;  /*Counter to keep track of the number of errors found */
    int num_forbidden_words = 27;
    int line_number = 0;
    char name[MAX_MACRO_LEN];/* A character array to store the name of a macro */
    char *pos;/* A pointer to the current position in a line of input */
    char forbidden_words[][10] = {
					    ".data", ".string", ".extern", ".entry", "mov", "cmp", "add", "sub", "lea", 
					    "not", "clr", "Inc", "Dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop",
					    "r0","r1","r2","r3","r4","r5","r6","r7"
		                 };


    /* Copy macro names from macro definition array to temporary array */
    for (i = 0; i < num_macros; i++) 
    {
        strcpy(macro_names[num_macro_names], macros[i].name);
        num_macro_names++;
    }
    rewind(infile);

    while (fgets(line, MAX_LINE_LEN, infile)) 
    {
        line_number++;
 	/* Skip any leading whitespace */
        j = 0;
        while (isspace(line[j])) 
	{
            j++;
        }
        
        if (strncmp(line + j, "mcr", 3) == 0) /* Check if line contains macro definition */
        {
                /* Delete macro name from temporary array if it appears in macro definition */          
                sscanf(line + j, "mcr %s", name);/* Read macro name */
		pos = line + j + 4 + strlen(name);/* Move pointer to end of macro name */
		while (*pos != '\0' && isspace(*pos)) /* Skip any whitespace after macro name */
		{
	       		pos++;
		}
		if (*pos != '\0') /* Check if there are any additional characters after macro name */
		{ 
		    fprintf(stderr, "Error on line %d: NO additional characters should come after macro name '%s'\n", line_number, name);
		    num_errors++;
		}

		for (i = 0; i < num_macro_names; i++) /* Delete macro name from temporary array if it appears in macro definition */
		{
		        if (strcmp(name, macro_names[i]) == 0) 
		        {
		            memmove(macro_names[i], macro_names[i+1], (num_macro_names - i - 1) * sizeof(char[MAX_MACRO_LEN]));
		            num_macro_names--;
		            break;
		        }
		}
		/* Check if macro name is a forbidden word */
		for (j = 0; j < num_forbidden_words; j++) 
		{
		        if (strcmp(name, forbidden_words[j]) == 0) 
		        {
		            fprintf(stderr, "Error on line %d: Macro name '%s' is a forbidden word\n", line_number, name);
		            num_errors++;
		        }
		}
		 /* Check for nested macro definitions */
		if (in_macro) 
		{
		        fprintf(stderr, "Error on line %d: Nested macro definitions are not allowed\n", line_number);
		        num_errors++;
		}
		/* Set in_macro flag and increment macro depth */
		in_macro = 1;
		macro_depth++;
        } 
	if (strstr(line, "endmcr") != NULL) 
	{
	    /* Check for endmcr mismatch */
	    in_macro = 0;
	    macro_depth--;
	    if (macro_depth < 0) 
	    {
		fprintf(stderr, "Error on line %d: Mismatched 'endmcr'\n", line_number);
		num_errors++;
	    }
	    /* Check if there are any additional characters after 'endmcr' */
	    pos = strstr(line, "endmcr");
	    pos += strlen("endmcr");
	    while (*pos != '\0') 
	    {
		if (!isspace(*pos)) 
		{
		    fprintf(stderr, "Error on line %d: No additional characters shoukd be after 'endmcr'\n", line_number);
		    num_errors++;
		    break;
		}
		pos++;
	    }
	} 
        else 
        {
            /* Check if line contains a macro name */
            pos = line;
            while (*pos != '\0') 
            {
                for (i = 0; i < num_macro_names; i++) 
                {
                    if (strncmp(pos, macro_names[i], strlen(macro_names[i])) == 0) 
                    {
                        /* Check if macro name is preceded by "mcr" */
                        if (pos == line || *(pos-1) != 'm') 
                        {
                            fprintf(stderr, "Error on line %d: Macro '%s' called before it is defined\n", line_number, macro_names[i]);
                            num_errors++;
                        }
                    }
                }
                pos++;
            }
        }

        /* Stop loop if all macros have been defined */
        if (num_macro_names == 0 && macro_depth == 0) 
        {
            break;
        }
    }/*end of while loop*/

    if (macro_depth > 0) 
    {
        fprintf(stderr, "Error on line %d: Mismatched 'mcr'\n", line_number);
        num_errors++;
    }
    return num_errors;
}/*end of valid_macros func*/





