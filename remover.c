
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int TargetBufferCount = 256;
int LShift(char *buffer, int count, int length_count) {
  if (buffer == NULL) return 0;
  for (int i = count; i < length_count ; i++) {
    if (i - count < 0) continue;
    buffer[i - count] = buffer[i];
  }
  return 1;

}
int CleanLog(FILE *Source, FILE *Result, char *buffer, int buffer_count){
  if (Source == NULL || Result == NULL  || buffer == NULL) return 0;
  int Start = -1;
  int End = -1;
  while (fgets(buffer, buffer_count, Source) != NULL) {
    int len = (int){strlen(buffer)};
    //remove CSI
    for (int i = 0; i < len; i++) {
      if (Start == -1) {
        if  (buffer[i] == '\x1B') Start = i;
      }
      else {
          if (buffer[i+1] >= 0x40 && buffer[i+1] <= 0x7E) End = i+1; // @ to ~
      }
      if (Start != -1 && End != -1 && Start <= End) {
        for (int ix = Start; ix <= End; ix++) {
          buffer[ix] = ' ';
        }
        printf("%d,%d\n",Start,End);
        Start = -1;
        End = -1;
      }
    }
    /*
    // remove more than 1 space
    int Space = 0;
    if (buffer[0] == ' ') {
      for (int i = 0; i < len;i++) {
        if (buffer[i] == ' ') Space += 1;
        else break;
        }
      LShift(buffer, Space, len);
    }
    */
    fputs(buffer, Result);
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
