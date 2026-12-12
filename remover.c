
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
Please Edit CommandLineStart and CommandLineEnd with given Instruction in README
*/
const char *CommandPStart = ">>";
const char *CommandPEnd = "";
const int TargetBufferCount = 256;

int ANSICleanLog(char* SourceFile,char* TargetFile){
  char buff[512];
  snprintf(buff,sizeof(buff),"bash Script.sh \"%s\" \"%s\"",SourceFile,TargetFile);
  printf("%s\n",buff);
  int Wr = system(buff);
  return 1;
}
int RemoveCommandPromt(char *CommandPStart,char *CommandPEnd){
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
  ANSICleanLog(argv[1], "workw.log" );
  return 0;
}
