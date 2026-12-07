/*
Purpose:
    This program accepts 3 command line arguments
        1 - The name of the file to read from, this will be argv[1]
        2 - the name of the first file to write to, this will be argv[2]
        3 - the name of the second file to write to, this will be argv[3]

    The user must provided 3 arguments, there will be 4 total arguments (inclusive of the program itself)
        - Should the user not provided 3 arguments along with the program, then it will error and exit

    - All 3 files will be opened
        - The input file will only be opened as read
        - the write files will be opened as write
    - The input file will be parsed line by line [argv1]
        - If the length of the parsed line is less than 20 characters
            - Then convert it to uppercase and write it to the first file [argv2]
        - Else
            - convert the lin eto lowercase and write it to the second file [argv3]
    - At EOF of the input file,
        - All files should be closed before the program ends
        - display the number of lines written to each file
*/

