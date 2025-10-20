#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME_SIZE 256
#define BUFFER_SIZE 1024

int main() {
    int choice;
    char filename[FILENAME_SIZE] = {0};
    char input_buffer[BUFFER_SIZE];
    FILE *file;
    int file_loaded = 0; // Флаг, что файл был успешно загружен

    while (1) {
        if (scanf("%d", &choice) != 1) {
            printf("n/a\n");
            while (getchar() != '\n'); // Очистка буфера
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
                while ((c = getchar()) != '\n' && c != EOF);

                // Чтение строки для добавления
                if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) {
                    printf("n/a\n\n");
                    break;
                }

                // Удаление символа новой строки если есть
                size_t len = strlen(input_buffer);
                if (len > 0 && input_buffer[len-1] == '\n') {
                    input_buffer[len-1] = '\0';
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

            case -1:
                return 0;

            default:
                printf("n/a\n\n");
                break;
        }
    }
}