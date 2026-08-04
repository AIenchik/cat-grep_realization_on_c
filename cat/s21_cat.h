#ifndef S21_CAT
#define S21_CAT

#include <getopt.h>
#include <stdio.h>
#include <unistd.h>

const struct option long_options[] = {
    {"number", no_argument, NULL, 'n'},
    {"number-nonblank", no_argument, NULL, 'b'},
    {"squeeze-blank", no_argument, NULL, 's'},
    {0, 0, 0, 0}};

typedef struct {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
} Flags;

int process_file(const char* filename, const Flags* flags, int* string_counter,
                 int* previous_char, int* empty_lines_counter);
int parse_flags(int argc, char* argv[], Flags* flags);
void v_flag(int* ch);
void e_flag(const Flags* flags, const int* ch);
void t_flag(const Flags* flags, int* ch);

#endif