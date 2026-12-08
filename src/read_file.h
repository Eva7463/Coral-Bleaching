#ifndef READ_FILE_H
#define READ_FILE_H

int read_file(char * fileName, double * table, int length, char *type, char *site, char *species, double temperature);

#endif

// .h file are "header files" used in C to be able to call the function it refers to in another file (#include) and use it