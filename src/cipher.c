#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_file(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("n/a\n");
    return;
  }

  int c;
  int has_content = 0;
  int last_char = 0;

  while ((c = fgetc(file)) != EOF) {
    putchar(c);
    has_content = 1;
    last_char = c;
  }

  fclose(file);

  if (!has_content) {
    printf("n/a\n");
  } else if (last_char != '\n') {
    printf("\n");
  }
}

int main() {
  char input[1000];

  while (1) {
    // Читаем команду
    if (scanf("%999s", input) != 1) {
      break;
    }

    if (strcmp(input, "-1") == 0) {
      break;
    }

    if (strcmp(input, "1") == 0) {
      // Читаем имя файла
      if (scanf("%999s", input) != 1) {
        printf("n/a\n");
        break;
      }
      // Если вместо имени файла -1, то ошибка
      if (strcmp(input, "-1") == 0) {
        printf("n/a\n");
        break;
      }
      process_file(input);
    } else {
      // Неизвестная команда
      printf("n/a\n");
      break;
    }
  }

  return 0;
}