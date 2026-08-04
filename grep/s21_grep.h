#ifndef S21_GREP
#define S21_GREP

#define _GNU_SOURCE
#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef enum {
  RESULT_MATCH = 0,
  RESULT_NO_MATCH = 1,
  RESULT_ERROR = 2
} FileStatus;

typedef struct {
  int e;
  int i;
  int v;
  int c;
  int l;
  int n;
  int multiple_files;
  char* pattern;
} Flags;

int parse_flags(int argc, char* argv[], Flags* flags);
FileStatus process_file(const char* filename, Flags* flags);
void process_line(int* found, int* match_lines, const Flags* flags, int count,
                  const regex_t* regex, char* line, const char* filename);
void pattern_add(Flags* flags, const char* new_pattern);

#endif