*This activity has been created as part of the 42 curriculum by nibrahee*

# Get Next Line (GNL)

## Description

This project is about reading from a file by getting it's content line by line. how is this gonna happen? By using repeated calls (using loop for example) to the ***get_next_line()*** function.

***get_next_line()*** function is a function used to return **only** one line from a specified file or it'll return a NULL if there is nothing to read or an error occurred.

**the prototype**
```bash
char	*get_next_line(int fd);
```
The function takes one argument which is the file descriptor of the file we are reading from.

**used functions in this project are**
1. Some of *libft* function i've wrote them again in the get_next_line_utils.c file :
    * ft_strlen
    * ft_strjoin
    * ft_strdup
    * ft_strchr
    * ft_substr
2. Other helper functions inside the get_next_line.c file :
    * ***read_file*** function : it takes the fd and a static buffer from the get_next_line() function to read the file and store what it read in the static buffer.
    ```bash
    static char	*read_file(int fd, char *stat_buffer);
    ```
    * ***extract_line*** function : it takes the static buffer as an argument, looks for the first line we'll find in the buffer (find a '\n or EOF) and return it.
    ```bash
    static char *extract_line(char *buffer);
    ```
    * ***move_to_next_line*** function : it also takes the static buffer and moves it to the next line, so next line becomes our first line.
    ```bash
    static char *move_to_next_line(char *buffer);
    ```
One of the goals to this project is to learn ***static variables***.
A static variable is initialized only once and isn't destroyed when function ends, it extends the lifetime of the variable till the end of the entire program.

## Instructions

Make sure to iclude the header file so you can use the function 
```bash
#include "get_next_line.h"
```
That is a simple main function you can use to try the function :
```bash
#include "get_next_line.h"
#include <stdio.h>

int main(void)
{
    int fd = open("file.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)) != NULL) {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return 0;
}
```
**How to comile?**
You will compile both files using the flags in addition to the -D BUFFER_size=n flag, it will define the buffer size for read().i'll suppose that the main function is written in main.c file
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=n get_next_line.c get_next_line_utils.c main.c 
```
## Resources
+ this guide is a very good start to understand how GNL works : [GNL](https://42-cursus.gitbook.io/guide/1-rank-01/get_next_line).
+ [File_descriptor](https://www.ibm.com/docs/en/aix/7.1.0?topic=volumes-using-file-descriptors).
+ [Input_output_system _calls](https://www.geeksforgeeks.org/c/input-output-system-calls-c-create-open-close-read-write/).
+ [static_variables](https://www.geeksforgeeks.org/c/static-variables-in-c/)

## Ai usege
+ clarifying theoretical concepts.
+ reviewing code structure and logic.
+ improving documentation clarity.
