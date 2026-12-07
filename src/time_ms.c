#include <stdio.h>
#include <stdlib.h>     // malloc()
#include <string.h>		// strlen(), strcat()
#include <time.h>       // clock(), CLOCKS_PER_SEC

#define TICK() clock_t X = clock();
#define TOCK() printf("\nTime: %.4f ms\n", (clock_t)(clock() - X) * 1e3 / CLOCKS_PER_SEC);

/*
 *****************************************************************
 * Important note: argv[0] is the command itself. 
 * Do not include it, otherwise the program loops on itself!
 *
 * Basically, this program concatenates argv[] (except argv[0]) in 
 * a string whose exact size memory is allocated to the heap, incl. 
 * whitespace between args and a null terminator to the last arg.
 * This string is then passed to system(), which is enclosed in a 
 * millisecond timer macro.
 *
 * Example: time_ms ls -l my_folder
 * 
 * argc = 4
 * argv[0] = "time_ms"
 * argv[1] = "ls"
 * argv[2] = "-l"
 * argv[3] = "my_folder"
 * 
 * str = "ls -l my_folder" (all args execpt argv[0])
 *     = argv[1] + " " + argv[2] + " " + argv[3] + "\0" 
 *
 * TICK(); system(str); TOCK();
 *
 * Then heap memory is freed so avoid leaking the command string.
 *
 * Jeff Gauthier - 2026.12.07
 ******************************************************************
 */

int main(int argc, char** argv)
{
    // if zero args, do not run
    if (argc == 1) return 1;

    // get char size of the concatenated command
    size_t length = 0;
    for(int i = 1; i < argc; i++) {
        // add extra byte for whitespace unless last argument is reached
        length += (i < argc-1) ? strlen(argv[i]) + 1 : strlen(argv[i]);
    }
    // add extra byte for the null terminator
    length += 1;

    // allocate exact heap memory to the concatenated string
    char* str = malloc(length);
    if(str == NULL) {
        perror("ERROR: Memory allocation failed!");
        exit(1);
    }

    // use strcat() to concatenate string piece-by-piece
    for(int i = 1; i < argc; i++) {
        strcat(str, argv[i]);
        if(i < argc-1) strcat(str, " ");
    }

    // DEBUG: print the concatenated command
    // printf("%s\n", str);

    // run command with timer
    TICK(); system(str); TOCK();

    // free heap memory
    free(str);

    return 0;
}
