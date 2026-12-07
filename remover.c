
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int TargetBufferCount = 256;

int CleanLog(FILE *Source, FILE *Result, char *buffer, int buffer_count){
  int Start = -1;
  int End = -1;
  while (fgets(buffer, buffer_count, Source) != NULL) {
    int len = (int){strlen(buffer)};
    for (int i = 0; i < len; i++) {
      if (Start == -1 && buffer[i] == '[') Start = i;
      else if (Start != -1) {
        if (buffer[i] == ' ') End = i;
        if (buffer[i] == '\n') End = i - 1;
      }
      else {
        End = -1;
      }
      if (Start != -1 && End != -1 && End >= Start) {
        for (int ix = Start; ix <= End; ix++) {
          buffer[ix] = ' ';
        }
        Start = -1;
        End = -1;
      }
      printf("%d,%d\n",Start,End);
    }
    fputs(buffer, Result);
    printf("%s",buffer);
  }
  return 1;
}
int main(int argc, char **argv) {
  if (argv[2] == NULL || argv[3] == NULL || argc == 1) {
    fprintf(stderr, "Usage: %s <target filename> <result filename>\n", argv[0]);
  }
  FILE  *ResultTarget = NULL;
  
  if (argv[2] == NULL) {
    printf("<Result Filename> not set. Writing Result to Cleanup.log\n");
    ResultTarget = fopen("Cleanup.log", "w");
  }
  else {
    ResultTarget = fopen(argv[2], "w");
  }
  FILE *MainTarget = fopen(argv[1], "r");
  if (MainTarget == NULL) {
    perror("Error Target File");
    return 1;
  }
  char buffer[TargetBufferCount];
  CleanLog(MainTarget, ResultTarget, buffer, TargetBufferCount);
  return 0;
}
