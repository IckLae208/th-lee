#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io.h"
void read_line(const char *prompt, char *buffer, int size) {
 printf("%s", prompt);
 if (!fgets(buffer, size, stdin)) { buffer[0]='\0'; return; }
 size_t n=strlen(buffer);
 if(n && buffer[n-1]=='\n') buffer[n-1]='\0';
 else { int c; while((c=getchar())!='\n' && c!=EOF){} }
}
int read_int(const char *prompt,int min,int max) {
 char s[100], *end; long v;
 for(;;) { read_line(prompt,s,sizeof(s)); v=strtol(s,&end,10);
  if(s[0] && *end=='\0' && v>=min && v<=max) return (int)v;
  printf("%d부터 %d 사이의 숫자를 입력하세요.\n",min,max);
 }
}
void pause_enter(void) { char s[8]; read_line("\n계속하려면 Enter를 누르세요...",s,sizeof(s)); }
