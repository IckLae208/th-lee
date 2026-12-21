#ifndef IO_H
#define IO_H
void read_line(const char *prompt, char *buffer, int size);
int read_int(const char *prompt, int min, int max);
void pause_enter(void);
#endif
