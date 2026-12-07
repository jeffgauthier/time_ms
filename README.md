# time_ms
My own implementation of a Unix "time"-like command, done mostly for C learning purposes.

# How it works
Basically, this program concatenates argv[] (except argv[0]) in a string whose exact size memory is allocated to the heap, incl. whitespace between args and a null terminator to the last arg.
This string is then passed to system(), which is enclosed in a millisecond timer macro.

Example: 
```
time_ms ls -l my_folder

argc = 4
argv[0] = "time_ms"
argv[1] = "ls"
argv[2] = "-l"
argv[3] = "my_folder"

str = "ls -l my_folder" (all args execpt argv[0])
    = argv[1] + " " + argv[2] + " " + argv[3] + "\0" 

TICK(); system(str); TOCK();
```
Then heap memory is freed so avoid leaking the command string.

# Usage

```
git clone [this repo]
cd time_ms
make
./time.ms [some_command]
```

