#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "logger.h"

#define FILENAME_SIZE 256
#define BUFFER_SIZE 1024
#define MAX_PATH_LEN 4096
#define LOG_MSG_SIZE 8192

void caesar_cipher(char *data, long size, int shift)
{
    shift = shift % 26;
    if (shift < 0)
    {
        shift += 26;
    }

    for (long i = 0; i < size; i++)
    {
        if (data[i] >= 'A' && data[i] <= 'Z')
        {
            data[i] = 'A' + (data[i] - 'A' + shift) % 26;
        }
        else if (data[i] >= 'a' && data[i] <= 'z')
        {
            data[i] = 'a' + (data[i] - 'a' + shift) % 26;
        }
    }
}

void simple_encrypt(const char *key, char *data, long size)
{
    size_t key_len = strlen(key);
    if (key_len == 0)
        return;

    for (long i = 0; i < size; i++)
    {
        data[i] = data[i] ^ key[i % key_len];
    }
}

int main()
{
    log_init("program.log");
    logcat(LOG_INFO, "Program started");

    int choice;
    char filename[FILENAME_SIZE] = {0};
    char input_buffer[BUFFER_SIZE];
    FILE *file;
    int file_loaded = 0;

    while (1)
    {
        if (scanf("%d", &choice) != 1)
        {
            printf("n/a\n");
            logcat(LOG_WARNING, "Invalid input format");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            if (scanf("%255s", filename) != 1)
            {
                printf("n/a\n");
                logcat(LOG_ERROR, "Failed to read filename");
                break;
            }

            file = fopen(filename, "r");
            if (file == NULL)
            {
                printf("n/a\n");
                file_loaded = 0;
                logcat(LOG_ERROR, "Failed to open file for reading");
            }
            else
            {
                file_loaded = 1;
                int has_content = 0;

                char log_message[LOG_MSG_SIZE];
                snprintf(log_message, sizeof(log_message),
                         "File '%s' opened successfully", filename);
                logcat(LOG_INFO, log_message);

                while (fgets(input_buffer, sizeof(input_buffer), file) != NULL)
                {
                    printf("%s", input_buffer);
                    has_content = 1;
                }

                if (!has_content)
                {
                    printf("n/a");
                    logcat(LOG_INFO, "File is empty");
                }
                fclose(file);

                snprintf(log_message, sizeof(log_message),
                         "File '%s' read completed", filename);
                logcat(LOG_INFO, log_message);
            }
            printf("\n");
            break;

        case 2:
            if (!file_loaded || filename[0] == '\0')
            {
                printf("n/a\n\n");
                logcat(LOG_WARNING, "No file loaded for appending");
                break;
            }

            int c;
            while ((c = getchar()) != '\n' && c != EOF);

            if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL)
            {
                printf("n/a\n\n");
                logcat(LOG_ERROR, "Failed to read input string");
                break;
            }

            size_t len = strlen(input_buffer);
            if (len > 0 && input_buffer[len - 1] == '\n')
            {
                input_buffer[len - 1] = '\0';
            }

            file = fopen(filename, "r");
            if (file == NULL)
            {
                printf("n/a\n\n");
                logcat(LOG_ERROR, "File no longer accessible");
                break;
            }
            fclose(file);

            file = fopen(filename, "a");
            if (file == NULL)
            {
                printf("n/a\n");
                logcat(LOG_ERROR, "Failed to open file for appending");
            }
            else
            {
                fprintf(file, "%s\n", input_buffer);
                fclose(file);

                // Убрана неиспользуемая переменная log_message
                char msg_part1[LOG_MSG_SIZE];
                snprintf(msg_part1, sizeof(msg_part1),
                         "String appended to file '%s'", filename);
                logcat(LOG_INFO, msg_part1);

                file = fopen(filename, "r");
                if (file == NULL)
                {
                    printf("n/a\n");
                    logcat(LOG_ERROR,
                           "Failed to open file for reading after append");
                }
                else
                {
                    int has_content = 0;
                    while (fgets(input_buffer, sizeof(input_buffer), file) !=
                           NULL)
                    {
                        printf("%s", input_buffer);
                        has_content = 1;
                    }
                    if (!has_content)
                    {
                        printf("n/a");
                    }
                    fclose(file);
                }
            }
            printf("\n");
            break;

        case 3:
        {
            char path[MAX_PATH_LEN];
            int shift;

            if (scanf("%4095s %d", path, &shift) != 2)
            {
                printf("n/a\n");
                logcat(LOG_ERROR, "Invalid input for Caesar cipher");
                break;
            }

            DIR *dir = opendir(path);
            if (dir == NULL)
            {
                printf("n/a\n");
                logcat(LOG_ERROR, "Failed to open directory");
                break;
            }

            char log_message[LOG_MSG_SIZE];
            snprintf(log_message, sizeof(log_message),
                     "Directory opened for Caesar cipher processing");
            logcat(LOG_INFO, log_message);

            int error = 0;
            struct dirent *entry;
            int processed_files = 0;

            while ((entry = readdir(dir)) != NULL)
            {
                char full_path[MAX_PATH_LEN];

                size_t path_len = strlen(path);
                size_t name_len = strlen(entry->d_name);

                if (path_len + name_len + 2 > MAX_PATH_LEN)
                {
                    error = 1;
                    logcat(LOG_ERROR, "Path too long");
                    break;
                }

                strcpy(full_path, path);
                strcat(full_path, "/");
                strcat(full_path, entry->d_name);

                struct stat st;
                if (stat(full_path, &st) != 0)
                {
                    error = 1;
                    continue;
                }

                if (S_ISREG(st.st_mode))
                {
                    if (name_len > 2 &&
                        strcmp(entry->d_name + name_len - 2, ".c") == 0)
                    {
                        FILE *file = fopen(full_path, "rb+");
                        if (file == NULL)
                        {
                            error = 1;
                            continue;
                        }

                        snprintf(
                            log_message, sizeof(log_message),
                            "File encrypted with Caesar cipher (shift: %d)",
                            shift);
                        logcat(LOG_INFO, log_message);

                        fseek(file, 0, SEEK_END);
                        long file_size = ftell(file);
                        fseek(file, 0, SEEK_SET);

                        if (file_size > 0)
                        {
                            char *buffer = (char *)malloc(file_size);
                            if (buffer == NULL)
                            {
                                fclose(file);
                                error = 1;
                                continue;
                            }

                            size_t read_size =
                                fread(buffer, 1, file_size, file);
                            if (read_size != (size_t)file_size)
                            {
                                free(buffer);
                                fclose(file);
                                error = 1;
                                continue;
                            }

                            caesar_cipher(buffer, file_size, shift);

                            fseek(file, 0, SEEK_SET);
                            size_t write_size =
                                fwrite(buffer, 1, file_size, file);
                            if (write_size != (size_t)file_size)
                            {
                                free(buffer);
                                fclose(file);
                                error = 1;
                                continue;
                            }

                            free(buffer);
                            processed_files++;
                        }
                        fclose(file);
                    }
                    else if (name_len > 2 &&
                             strcmp(entry->d_name + name_len - 2, ".h") == 0)
                    {
                        FILE *file = fopen(full_path, "w");
                        if (file == NULL)
                        {
                            error = 1;
                            continue;
                        }
                        fclose(file);

                        logcat(LOG_INFO, "File cleared");
                        processed_files++;
                    }
                }
            }

            closedir(dir);

            if (error)
            {
                printf("n/a\n");
                logcat(LOG_ERROR,
                       "Errors occurred during Caesar cipher processing");
            }
            else
            {
                printf("ok\n");
                snprintf(
                    log_message, sizeof(log_message),
                    "Caesar cipher processing completed. Files processed: %d",
                    processed_files);
                logcat(LOG_INFO, log_message);
            }
            break;
        }

        case 4:
        {
            char path[MAX_PATH_LEN];
            char key[64];

            if (scanf("%4095s %63s", path, key) != 2)
            {
                printf("n/a\n");
                logcat(LOG_ERROR, "Invalid input for simple encryption");
                break;
            }

            DIR *dir = opendir(path);
            if (dir == NULL)
            {
                printf("n/a\n");
                logcat(LOG_ERROR, "Failed to open directory");
                break;
            }

            char log_message[LOG_MSG_SIZE];
            snprintf(log_message, sizeof(log_message),
                     "Directory opened for simple encryption processing");
            logcat(LOG_INFO, log_message);

            int error = 0;
            struct dirent *entry;
            int processed_files = 0;

            while ((entry = readdir(dir)) != NULL)
            {
                char full_path[MAX_PATH_LEN];

                size_t path_len = strlen(path);
                size_t name_len = strlen(entry->d_name);

                if (path_len + name_len + 2 > MAX_PATH_LEN)
                {
                    error = 1;
                    logcat(LOG_ERROR, "Path too long");
                    break;
                }

                strcpy(full_path, path);
                strcat(full_path, "/");
                strcat(full_path, entry->d_name);

                struct stat st;
                if (stat(full_path, &st) != 0)
                {
                    error = 1;
                    continue;
                }

                if (S_ISREG(st.st_mode))
                {
                    if (name_len > 2 &&
                        strcmp(entry->d_name + name_len - 2, ".c") == 0)
                    {
                        FILE *file = fopen(full_path, "rb+");
                        if (file == NULL)
                        {
                            error = 1;
                            continue;
                        }

                        logcat(LOG_INFO,
                               "File encrypted with simple encryption");

                        fseek(file, 0, SEEK_END);
                        long file_size = ftell(file);
                        fseek(file, 0, SEEK_SET);

                        if (file_size > 0)
                        {
                            char *buffer = (char *)malloc(file_size);
                            if (buffer == NULL)
                            {
                                fclose(file);
                                error = 1;
                                continue;
                            }

                            size_t read_size =
                                fread(buffer, 1, file_size, file);
                            if (read_size != (size_t)file_size)
                            {
                                free(buffer);
                                fclose(file);
                                error = 1;
                                continue;
                            }

                            simple_encrypt(key, buffer, file_size);

                            fseek(file, 0, SEEK_SET);
                            size_t write_size =
                                fwrite(buffer, 1, file_size, file);
                            if (write_size != (size_t)file_size)
                            {
                                free(buffer);
                                fclose(file);
                                error = 1;
                                continue;
                            }

                            free(buffer);
                            processed_files++;
                        }
                        fclose(file);
                    }
                    else if (name_len > 2 &&
                             strcmp(entry->d_name + name_len - 2, ".h") == 0)
                    {
                        FILE *file = fopen(full_path, "w");
                        if (file == NULL)
                        {
                            error = 1;
                            continue;
                        }
                        fclose(file);

                        logcat(LOG_INFO, "File cleared");
                        processed_files++;
                    }
                }
            }

            closedir(dir);

            if (error)
            {
                printf("n/a\n");
                logcat(LOG_ERROR,
                       "Errors occurred during simple encryption processing");
            }
            else
            {
                printf("ok\n");
                snprintf(log_message, sizeof(log_message),
                         "Simple encryption processing completed. Files "
                         "processed: %d",
                         processed_files);
                logcat(LOG_INFO, log_message);
            }
            break;
        }

        case -1:
            logcat(LOG_INFO, "Program exiting");
            log_close();
            return 0;

        default:
            printf("n/a\n\n");
            logcat(LOG_WARNING, "Invalid menu option selected");
            break;
        }
    }
}