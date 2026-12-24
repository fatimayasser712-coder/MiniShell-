rofessional enough to submit.
CSE233 – Operating Systems
Assignment 3: Mini Shell – Theory Answers
1. What is a Shell?
A shell is a program that allows users to communicate with the operating system through commands. It takes the commands entered by the user, understands them, and runs the requested programs.
In our Mini Shell project, we use Flex and Bison to read and process commands, then execute them using POSIX system calls.
2. What is a Process?
A process is simply a program while it is running. Each process has its own process ID (PID), memory, and execution state.
In our Mini Shell, when the user enters an external command, the shell creates a child process to run it while the main shell continues running.
3. What is the fork() System Call?
The fork() system call is used to create a new process, called a child process. The child is created by duplicating the parent process.
It returns three possible values:
A negative value if creating the process fails.
Zero if the function is running in the child process.
The child's PID if it is running in the parent process.
In our project, we use fork() to create a child process that will execute external commands.
4. What is the execvp() Function?
The execvp() function is used to run a new program by replacing the current process with it.
It takes the command name and its arguments, and searches for the program using the PATH environment variable.
In our Mini Shell, the child process calls execvp() to execute the command entered by the user.
5. What is the waitpid() System Call?
The waitpid() system call allows the parent process to wait until a specific child process finishes executing.
We use it in our Mini Shell to make sure the shell waits for the command to finish before accepting the next command. It also allows the parent to collect the child's exit status.
6. What is the Difference Between fork() and execvp()?
The main difference is that fork() creates a new process, while execvp() replaces the current process with a new program.
In our Mini Shell, both functions work together. First, fork() creates a child process, then the child uses execvp() to run the requested command.
7. What is a Pipe?
A pipe is a way for two processes to communicate by passing data from one process to another.
In a shell, a pipe connects the output of one command to the input of another command.
For example:
ls | wc -l
8. What is dup2()?
The dup2() system call is used to duplicate one file descriptor onto another.
It is useful when we want to change where a command gets its input or sends its output.
In our Mini Shell, we use dup2() to connect pipes and handle input and output redirection.
9. What is I/O Redirection?
I/O redirection allows us to change the normal input or output of a command. Instead of displaying the output on the screen, for example, we can save it in a file.
Our Mini Shell supports three types of redirection:
< takes input from a file.
> sends output to a file, creating it or replacing its existing content.
>> adds output to the end of an existing file.
We use open() to open the files and dup2() to redirect the input or output.
10. What are File Descriptors?
File descriptors are numbers that a process uses to identify and access open files or input/output streams.
There are three standard file descriptors:
0: Standard input (stdin), usually the keyboard.
1: Standard output (stdout), usually the screen.
2: Standard error (stderr), used for error messages.
In our project, these file descriptors are important for handling pipes and redirection.
11. What are Built-in Commands?
Built-in commands are commands that are implemented directly inside the shell instead of running as separate external programs.
Our Mini Shell supports three built-in commands:
cd: Changes the current working directory.
pwd: Displays the current working directory.
exit: Closes the shell.
These commands need to run inside the main shell process. For example, if cd runs in a child process, the directory change will not affect the main shell.
12. What are Environment Variables?
Environment variables are values that store information about the system and its environment. They can also be passed from one process to another.
Our Mini Shell supports environment variable expansion using $VAR.
For example, when the user enters $HOME, the shell replaces it with the value of the HOME variable.
We use the getenv() function to get the value of an environment variable. If the variable does not exist, it is replaced with an empty string.
13. What are Lex/Flex and Yacc/Bison?
Flex and Bison are tools that help us read and understand commands entered by the user.
Flex: Reads the input and identifies different tokens, such as words, pipes, and redirection symbols.
Bison: Takes these tokens and uses grammar rules to check whether the command is written correctly and organize its structure.
In our project:
shell.l contains the lexical rules used by Flex.
shell.y contains the grammar rules used by Bison.
Both tools work together to process user commands before they are executed.
14. Why is Error Handling Important?
Error handling is important because users may enter incorrect commands or try to perform operations that are not allowed.
Our Mini Shell should handle situations such as unknown commands, failed directory changes, problems opening files, and syntax errors.
Instead of crashing when an error happens, the shell should display a clear error message and continue accepting new commands.
15. What is the Purpose of a Makefile?
A Makefile makes the process of compiling our project easier by automating the required commands.
In our project, it handles the different compilation steps:
Uses Bison to generate the parser.
Uses Flex to generate the scanner.
Uses GCC to compile the source files.
After compilation, it creates an executable file called minishell.
We use make to build the project and make clean to remove generated files and the executable.