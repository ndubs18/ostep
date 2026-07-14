#include<stdio.h>
#include<string.h>
#include <stdlib.h>

//case sensitive
// argc == 1 -> return 1 print: wgrep: searchterm [file ...]\n
// argc == 2 -> read from standard input
// if search term == '' then either match everything or nothing
// if it encounters a file that cannot be opened, return 1 and it should print: wgrep: cannot open file\n
// else return 0
int main(int argc, char* argv[]) {
  if (argc == 1) {
    printf("wgrep: searchterm [file ...]\n");
    return 1;
  }

  if (strcmp("", argv[1]) == 0) {
    return 0;
  }

  if (argc == 2) {
    char read[100] = {0};
    while(fgets(read, 100, stdin) != NULL) {
      if (strstr(read, argv[1]) != NULL) {
        printf("%s", read);
      }
    }
    return 0;
  }

  char* read = NULL;
  for (int i = 2; i < argc; ++i) {
    FILE * file = fopen(argv[i], "r");
    size_t lineCap = 0;
    if (file == NULL) {
      printf("wgrep: cannot open file\n");
      return 1;
    }
    while (getline(&read, &lineCap, file) >= 0) {
      if (strstr(read, argv[1]) != NULL) {
        printf("%s", read);
      }
    }
    free(read);
    fclose(file);
  }
  return 0;
}
