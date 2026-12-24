Mini Shell – CSE233 Assignment 3

Project Description

Mini Shell is a simple command-line interpreter implemented in C. It supports basic shell operations using Flex and Bison for lexical analysis and parsing.

Requirements

* GCC
* Flex
* Bison
* Make

Project Structure

CSE233-MiniShell/
├── src/
│   ├── main.c
│   ├── shell.h
│   ├── shell.l
│   ├── shell.y
│   ├── executor.c
│   └── builtins.c
├── documentation/
├── screenshots/
├── Makefile
└── README.md

Compilation

Compile the project using:

make

To remove generated files and the executable:

make clean

Running the Shell

Start Mini Shell using:

./minishell

Supported Features

* Interactive command prompt.
* External command execution using fork and execvp.
* Built-in commands: cd, pwd, and exit.
* Environment variable expansion.
* Input redirection using <.
* Output redirection using >.
* Append redirection using >>.
* Single-command pipeline using |.
* Error handling for invalid commands.

Example Commands

pwd
ls
echo Hello World
cd src
ls | wc -l
echo Hello > output.txt
cat < output.txt
echo Another line >> output.txt
exit

Fatima Yasser 24100600