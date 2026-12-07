# time_ms
My own implementation of a Unix "time"-like command, done mostly for C learning purposes.

# Usage
```
git clone [this repo]
cd time_ms; make
./time.ms [some_command]
```

# How it works
Basically, this program concatenates `argv[]` (except `argv[0]`, which contains the program name) in a string whose exact size memory is allocated to the heap, incl. whitespace between args and a null terminator to the last arg.
This string is then passed to `system()`, which I enclosed in a millisecond timer macro.

# Example 
```
time_ms ls -l my_folder
```
The command has 4 arguments, therefore:
```
argc = 4
argv[0] = "time_ms"        (6 chars)
argv[1] = "ls"             (2 chars)
argv[2] = "-l"             (2 chars)
argv[3] = "my_folder"      (9 chars)
```
With `strcat()`, we iterate through args to build a string containing all args except argv[0].
Memory is allocated in the heap first, incl. whitespace and the null terminator:
```
argv[1] + " " + argv[2] + " " + argv[3] + "\0"
7b + 1b + 2b + 1b + 2b + 1b + 9b + 1b = 24b 
```
Then arguments are concatenated to this string one by one.

After that, the command is run via `system()` enclosed in a clock time macro (see `src/time_ms.c` define lines). 
```
TICK(); system(str); TOCK();
```
Then heap memory is freed so avoid leaking the command string.

