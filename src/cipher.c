#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define FILENAME_SIZE 256
#define BUFFER_SIZE 1024
#define MAX_PATH_LEN 4096

void caesar_cipher(char *data, long size, int shift) {
  // Нормализуем сдвиг к диапазону [0, 25]
  shift = shift % 26;
  if (shift < 0) {
    shift += 26;
  }

  for (long i = 0; i < size; i++) {
    if (data[i] >= 'A' && data[i] <= 'Z') {
      data[i] = 'A' + (data[i] - 'A' + shift) % 26;
    } else if (data[i] >= 'a' && data[i] <= 'z') {
      data[i] = 'a' + (data[i] - 'a' + shift) % 26;
    }
  }
}

int main() {
  int choice;
  char filename[FILENAME_SIZE] = {0};
  char input_buffer[BUFFER_SIZE];
  FILE *file;
  int file_loaded = 0; // Флаг, что файл был успешно загружен

  while (1) {
    if (scanf("%d", &choice) != 1) {
      printf("n/a\n");
      while (getchar() != '\n')
        ; // Очистка буфера
      continue;
    }

    switch (choice) {
    case 1:
      if (scanf("%255s", filename) != 1) {
        printf("n/a\n");
        break;
      }

      file = fopen(filename, "r");
      if (file == NULL) {
        printf("n/a\n");
        file_loaded = 0;
      } else {
        file_loaded = 1;
        int has_content = 0;

        // Читаем и выводим содержимое файла
        while (fgets(input_buffer, sizeof(input_buffer), file) != NULL) {
          printf("%s", input_buffer);
          has_content = 1;
        }

        if (!has_content) {
          printf("n/a");
        }
        fclose(file);
      }
      printf("\n");
      break;

    case 2:
      if (!file_loaded || filename[0] == '\0') {
        printf("n/a\n\n");
        break;
      }

      // Очистка буфера ввода
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;

      // Чтение строки для добавления
      if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) {
        printf("n/a\n\n");
        break;
      }

      // Удаление символа новой строки если есть
      size_t len = strlen(input_buffer);
      if (len > 0 && input_buffer[len - 1] == '\n') {
        input_buffer[len - 1] = '\0';
      }

      // Проверка существования файла
      file = fopen(filename, "r");
      if (file == NULL) {
        printf("n/a\n\n");
        break;
      }
      fclose(file);

      // Добавление в файл
      file = fopen(filename, "a");
      if (file == NULL) {
        printf("n/a\n");
      } else {
        fprintf(file, "%s\n", input_buffer);
        fclose(file);

        // Вывод обновленного содержимого
        file = fopen(filename, "r");
        if (file == NULL) {
          printf("n/a\n");
        } else {
          int has_content = 0;
          while (fgets(input_buffer, sizeof(input_buffer), file) != NULL) {
            printf("%s", input_buffer);
            has_content = 1;
          }
          if (!has_content) {
            printf("n/a");
          }
          fclose(file);
        }
      }
      printf("\n");
      break;

    case 3: {
      char path[MAX_PATH_LEN];
      int shift;

      // Считываем путь и сдвиг
      if (scanf("%4095s %d", path, &shift) != 2) {
        printf("n/a\n");
        break;
      }

      // Открываем директорию
      DIR *dir = opendir(path);
      if (dir == NULL) {
        printf("n/a\n");
        break;
      }

      int error = 0;
      struct dirent *entry;

      // Обрабатываем каждый элемент директории
      while ((entry = readdir(dir)) != NULL) {
        char full_path[MAX_PATH_LEN];

        // Безопасное формирование полного пути без snprintf
        size_t path_len = strlen(path);
        size_t name_len = strlen(entry->d_name);

        // Проверяем, что полный путь не превысит буфер
        if (path_len + name_len + 2 > MAX_PATH_LEN) {
          error = 1;
          break;
        }

        // Формируем полный путь вручную
        strcpy(full_path, path);
        strcat(full_path, "/");
        strcat(full_path, entry->d_name);

        struct stat st;
        if (stat(full_path, &st) != 0) {
          continue; // Пропускаем файлы, к которым нет доступа
        }

        // Проверяем, что это обычный файл
        if (S_ISREG(st.st_mode)) {
          // Обрабатываем .c файлы (шифрование Цезаря)
          if (name_len > 2 && strcmp(entry->d_name + name_len - 2, ".c") == 0) {
            FILE *file = fopen(full_path, "rb+");
            if (file == NULL) {
              error = 1;
              break;
            }

            // Определяем размер файла
            fseek(file, 0, SEEK_END);
            long file_size = ftell(file);
            fseek(file, 0, SEEK_SET);

            if (file_size > 0) {
              char *buffer = (char *)malloc(file_size);
              if (buffer == NULL) {
                fclose(file);
                error = 1;
                break;
              }

              // Читаем содержимое файла
              size_t read_size = fread(buffer, 1, file_size, file);
              if (read_size != (size_t)file_size) {
                free(buffer);
                fclose(file);
                error = 1;
                break;
              }

              // Применяем шифр Цезаря
              caesar_cipher(buffer, file_size, shift);

              // Записываем обратно в файл
              fseek(file, 0, SEEK_SET);
              size_t write_size = fwrite(buffer, 1, file_size, file);
              if (write_size != (size_t)file_size) {
                free(buffer);
                fclose(file);
                error = 1;
                break;
              }

              free(buffer);
            }
            fclose(file);
          }
          // Обрабатываем .h файлы (очистка)
          else if (name_len > 2 &&
                   strcmp(entry->d_name + name_len - 2, ".h") == 0) {
            FILE *file = fopen(full_path, "w");
            if (file == NULL) {
              error = 1;
              break;
            }
            fclose(file);
          }
        }
      }

      closedir(dir);

      if (error) {
        printf("n/a\n");
      } else {
        printf("ok\n");
      }
      break;
    }

    case -1:
      return 0;

    default:
      printf("n/a\n\n");
      break;
    }
  }
}