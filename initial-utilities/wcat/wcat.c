#include<stdio.h>
// Your program wcat can be invoked with one or more files on the command line; it should just print out each file in turn.

// In all non-error cases, wcat should exit with status code 0, usually by returning a 0 from main() (or by calling exit(0)).

// If no files are specified on the command line, wcat should just exit and return 0. Note that this is slightly different than the behavior of normal UNIX cat (if you'd like to, figure out the difference).

// If the program tries to fopen() a file and fails, it should print the exact message "wcat: cannot open file" (followed by a newline) and exit with status code 1. If multiple files are specified on the command line, the files should be printed out in order until the end of the file list is reached or an error opening a file is reached (at which point the error message is printed and wcat exits).


#define CHUNK_WIDTH 100

int readFile(char * filePath) {
  FILE * file = fopen(filePath, "r");
  if (file == NULL) {
     printf("wcat: cannot open file\n");
     return 0;
  }
  char read[CHUNK_WIDTH] = {0};
  // Primer
  if (fgets(read, CHUNK_WIDTH, file) == NULL) {
    fclose(file);
    return 1;
  }
    printf("%s", read);

    while (fgets(read, CHUNK_WIDTH, file) != NULL) {
      printf("%s", read);
    }

    fclose(file);
    return 1;
}

int main(int argc, char* argv[]) {

  if (argc == 1) {
    return 0;
  }

  for (size_t i = 1; i < argc; ++i) {
    int res = readFile(argv[i]);
      if (!res) {
        return 1;
      }
  }

  return 0;
}

