#include "s21_cat.h"

int main(int argc, char* argv[]) {
  int status = 0;
  int string_counter = 1;
  int previous_char = '\n';
  int empty_lines_counter = 0;
  Flags flags = {0};
  if (argc < 2) {
    fprintf(stderr, "You need to enter a file name!");
    status = 1;
  } else if (parse_flags(argc, argv, &flags)) {
    if (argc == optind) {
      fprintf(stderr, "You need to enter file name after flag!");
      status = 1;
    } else {
      for (int i = optind; i < argc; i++) {
        if (process_file(argv[i], &flags, &string_counter, &previous_char,
                         &empty_lines_counter) != 1)
          status = 1;
      }
    }
  } else
    status = 1;
  return status;
}

int parse_flags(int argc, char* argv[], Flags* flags) {
  int opt = 0;
  int status = 1;

  while ((opt = getopt_long(argc, argv, "benstvET", long_options, NULL)) !=
         -1) {
    switch (opt) {
      case 'b':
        flags->b = 1;
        break;
      case 'e':
        flags->e = 1;
        flags->v = 1;
        break;
      case 'n':
        flags->n = 1;
        break;
      case 's':
        flags->s = 1;
        break;
      case 't':
        flags->t = 1;
        flags->v = 1;
        break;
      case 'v':
        flags->v = 1;
        break;
      case 'E':
        flags->e = 1;
        break;
      case 'T':
        flags->t = 1;
        break;
      default:
        status = 0;
        break;
    }
    if (flags->b) {
      flags->n = 0;
    }
  }
  return status;
}

int process_file(const char* filename, const Flags* flags, int* string_counter,
                 int* previous_char, int* empty_lines_counter) {
  int ch;
  int status = 1;

  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    perror(filename);
    status = 0;
  }
  while (status && (ch = fgetc(file)) != EOF) {
    int original_ch = ch;
    int skip_line = 0;
    if (flags->s && *previous_char == '\n' && ch == '\n') {
      (*empty_lines_counter)++;
      if (*empty_lines_counter > 1) skip_line = 1;
    } else {
      *empty_lines_counter = 0;
    }
    if (!skip_line) {
      if (flags->b && *previous_char == '\n' && ch != '\n') {
        printf("%6d\t", (*string_counter)++);
      } else if (flags->n && *previous_char == '\n') {
        printf("%6d\t", (*string_counter)++);
      }
      e_flag(flags, &ch);
      t_flag(flags, &ch);
      if (flags->v) {
        v_flag(&ch);
      }
      putchar(ch);
    }
    *previous_char = original_ch;
  }
  if (file != NULL) {
    fclose(file);
  }
  return status;
}

void v_flag(int* ch) {
  if (*ch >= 0 && *ch < 32 && *ch != 9 && *ch != 10) {
    *ch += 64;
    printf("%s", "^");
  } else if (*ch == 127) {
    *ch = '?';
    printf("%s", "^");
  } else if (*ch >= 128) {
    printf("%s", "M-");
    if (*ch >= 128 + 32) {
      if (*ch == 255) {
        *ch = '?';
        printf("%s", "^");
      } else {
        *ch -= 128;
      }
    } else {
      *ch = *ch - 128 + 64;
      printf("%s", "^");
    }
  }
}

void e_flag(const Flags* flags, const int* ch) {
  if (flags->e) {
    if (*ch == '\n') {
      printf("%s", "$");
    }
  }
}

void t_flag(const Flags* flags, int* ch) {
  if (flags->t) {
    if (*ch == '\t') {
      putchar('^');
      *ch = 'I';
    }
  }
}