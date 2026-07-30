# Reverse Line Order Program

## What it does

This program reads text from a file or stdin and writes it in a reverse order into a file or prints it to stdout

## How to compile it

Use GCC:

``` bash
gcc -o reverse reverse.c
```

## How to run it

- Run with no arguments to read from standard input and write to standard output:

./reverse

Write text

ctrl + D to end


- Run with an input file:

./reverse input.txt


- Run with both an input file and an output file:

./reverse input.txt output.txt

## Known assumptions

- The input file must exist and be readable.
- The output file must be writable.
- The program works with text files.
- The input and output file names cannot be the same.
- The final line of the input may or may not end with \n; the program handles both cases.
- With one filename, that file is used as input and output goes to stdout.
- With two filenames, the first is input and the second is output.
- There is no fixed maximum number of lines; memory usage increases with the size of the input because all lines are stored before  printing.
