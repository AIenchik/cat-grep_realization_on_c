#include "s21_grep.h"

int main(int argc, char* argv[]) {
  int status = 0;
  Flags flags = {0};

  if (argc < 2) {
    status = 2;
  } else if (parse_flags(argc, argv, &flags)) {
    if (argc == optind) {
      status = 2;
      fprintf(stderr, "You must enter a filename\n");
    } else {
      flags.multiple_files = (argc - optind) > 1;
      int any_match = 0;
      int any_error = 0;

      for (int i = optind; i < argc; i++) {
        FileStatus result = process_file(argv[i], &flags);
        if (result == RESULT_MATCH) any_match = 1;
        if (result == RESULT_ERROR) any_error = 1;
      }

      if (any_error) {
        status = 2;
      } else if (any_match) {
        status = 0;
      } else {
        status = 1;
      }
    }
  } else {
    status = 2;
  }

  free(flags.pattern);
  return status;
}

int parse_flags(int argc, char* argv[], Flags* flags) {
  int opt = 0;
  int status = 1;
  while ((opt = getopt(argc, argv, "e:ivcln")) != -1) {
    switch (opt) {
      case 'e':
        flags->e = 1;
        pattern_add(flags, optarg);
        break;
      case 'i':
        flags->i = REG_ICASE;
        break;
      case 'v':
        flags->v = 1;
        break;
      case 'c':
        flags->c = 1;
        break;
      case 'l':
        flags->l = 1;
        break;
      case 'n':
        flags->n = 1;
        break;
      default:
        status = 0;
        break;
    }
  }
  if (status && !(flags->e) && (optind < argc)) {
    pattern_add(flags, argv[optind]);
    optind++;
  }
  return status;
}

FileStatus process_file(const char* filename, Flags* flags) {
  FileStatus status = RESULT_ERROR;
  int found = 0;
  int match_lines = 0;
  char* line = NULL;
  size_t len = 0;
  regex_t regex;
  int error = regcomp(&regex, flags->pattern, REG_EXTENDED | flags->i);
  if (!error) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
      perror(filename);
    } else {
      int count = 1;
      while (getline(&line, &len, file) != -1) {
        process_line(&found, &match_lines, flags, count, &regex, line,
                     filename);
        count++;
      }
      if (flags->c && !flags->l) {
        if (flags->multiple_files) {
          printf("%s:", filename);
        }
        printf("%d\n", match_lines);
      }
      if (flags->l && found) {
        printf("%s\n", filename);
      }
      status = found ? RESULT_MATCH : RESULT_NO_MATCH;
      free(line);
      fclose(file);
    }
    regfree(&regex);
  }
  return status;
}

void process_line(int* found, int* match_lines, const Flags* flags, int count,
                  const regex_t* regex, char* line, const char* filename) {
  int match = (regexec(regex, line, 0, NULL, 0) == 0) != flags->v;
  if (match) {
    *found = 1;
    (*match_lines)++;
  }
  if (match && !flags->c && !flags->l) {
    if (flags->multiple_files) {
      printf("%s:", filename);
    }
    if (flags->n) {
      printf("%d:", count);
    }
    printf("%s", line);
    if (line[strlen(line) - 1] != '\n') {
      putchar('\n');
    }
  }
}

void pattern_add(Flags* flags, const char* new_pattern) {
  int is_first_pattern = (flags->pattern == NULL);
  size_t current_len = is_first_pattern ? 0 : strlen(flags->pattern);
  size_t total_len =
      current_len + (is_first_pattern ? 0 : 1) + strlen(new_pattern) + 1;

  char* resized = realloc(flags->pattern, total_len);
  if (resized == NULL) {
    fprintf(stderr, "grep: memory allocation failed\n");
    exit(1);
  }
  flags->pattern = resized;

  if (is_first_pattern) {
    flags->pattern[0] = '\0';
  } else {
    strcat(flags->pattern, "|");
  }
  strcat(flags->pattern, new_pattern);
}