#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_USERS 100
#define MAX_LOGIN_LEN 7
#define MAX_COMMANDS 1000

typedef struct {
    char login[MAX_LOGIN_LEN];
    int pin;
    int command_limit;
    int commands_used;
} User;

typedef struct {
    User users[MAX_USERS];
    int user_count;
} UserDatabase;

UserDatabase db = {0};

int load_users() {
    FILE *fp = fopen("users.dat", "rb");
    if (fp == NULL) {
        return 0; // File doesn't exist yet
    }
    
    size_t read_count = fread(&db, sizeof(UserDatabase), 1, fp);
    fclose(fp);
    return (read_count == 1) ? 1 : 0;
}

int save_users() {
    FILE *fp = fopen("users.dat", "wb");
    if (fp == NULL) {
        printf("Error: Cannot save user database\n");
        return 0;
    }
    
    size_t written = fwrite(&db, sizeof(UserDatabase), 1, fp);
    fclose(fp);
    return (written == 1) ? 1 : 0;
}

int find_user(const char *login) {
    for (int i = 0; i < db.user_count; i++) {
        if (strcmp(db.users[i].login, login) == 0) {
            return i;
        }
    }
    return -1;
}

int is_valid_login(const char *login) {
    int len = strlen(login);
    if (len == 0 || len > 6) return 0;
    
    for (int i = 0; i < len; i++) {
        if (!isalnum(login[i])) return 0;
    }
    return 1;
}

int register_user() {
    if (db.user_count >= MAX_USERS) {
        printf("Error: Maximum number of users reached\n");
        return 0;
    }
    
    char login[MAX_LOGIN_LEN];
    int pin;
    
    printf("Registration\n");
    printf("Enter login (max 6 alphanumeric characters): ");
    if (scanf("%6s", login) != 1) {
        printf("Error: Invalid input\n");
        return 0;
    }
    
    if (!is_valid_login(login)) {
        printf("Error: Invalid login format\n");
        return 0;
    }
    
    if (find_user(login) != -1) {
        printf("Error: User already exists\n");
        return 0;
    }
    
    printf("Enter PIN (0-100000): ");
    if (scanf("%d", &pin) != 1 || pin < 0 || pin > 100000) {
        printf("Error: Invalid PIN\n");
        return 0;
    }
    
    strcpy(db.users[db.user_count].login, login);
    db.users[db.user_count].pin = pin;
    db.users[db.user_count].command_limit = MAX_COMMANDS;
    db.users[db.user_count].commands_used = 0;
    db.user_count++;
    
    if (save_users()) {
        printf("User registered successfully\n");
        return 1;
    } else {
        db.user_count--; // Rollback
        printf("Error: Failed to save user\n");
        return 0;
    }
}

int login_user() {
    char login[MAX_LOGIN_LEN];
    int pin;
    
    printf("Login\n");
    printf("Enter login: ");
    if (scanf("%6s", login) != 1) {
        printf("Error: Invalid input\n");
        return -1;
    }
    
    printf("Enter PIN: ");
    if (scanf("%d", &pin) != 1) {
        printf("Error: Invalid input\n");
        return -1;
    }
    
    int user_index = find_user(login);
    if (user_index == -1 || db.users[user_index].pin != pin) {
        printf("Error: Invalid credentials\n");
        return -1;
    }
    
    printf("Login successful. Welcome, %s!\n", login);
    return user_index;
}

void show_time() {
    time_t rawtime;
    struct tm *timeinfo;
    
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    
    printf("Current time: %02d:%02d:%02d\n", 
           timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
}

void show_date() {
    time_t rawtime;
    struct tm *timeinfo;
    
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    
    printf("Current date: %02d:%02d:%04d\n", 
           timeinfo->tm_mday, timeinfo->tm_mon + 1, timeinfo->tm_year + 1900);
}

void howmuch_command() {
    char datetime_str[20];
    char flag[10];
    
    printf("Enter datetime (dd:MM:yyyy hh:mm:ss): ");
    if (scanf("%19s", datetime_str) != 1) {
        printf("Error: Invalid input\n");
        return;
    }
    
    printf("Enter flag (-s, -m, -h, -y): ");
    if (scanf("%9s", flag) != 1) {
        printf("Error: Invalid input\n");
        return;
    }
    
    // Parse input datetime
    struct tm input_time = {0};
    if (sscanf(datetime_str, "%d:%d:%d", &input_time.tm_mday, 
               &input_time.tm_mon, &input_time.tm_year) != 3) {
        printf("Error: Invalid date format\n");
        return;
    }
    
    // Continue reading time part
    char time_str[10];
    printf("Enter time (hh:mm:ss): ");
    if (scanf("%9s", time_str) != 1) {
        printf("Error: Invalid input\n");
        return;
    }
    
    if (sscanf(time_str, "%d:%d:%d", &input_time.tm_hour, 
               &input_time.tm_min, &input_time.tm_sec) != 3) {
        printf("Error: Invalid time format\n");
        return;
    }
    
    input_time.tm_mon--; // Month is 0-based
    input_time.tm_year -= 1900; // Year is years since 1900
    
    time_t input_timestamp = mktime(&input_time);
    time_t current_timestamp = time(NULL);
    
    if (input_timestamp == -1) {
        printf("Error: Invalid datetime\n");
        return;
    }
    
    double diff = difftime(current_timestamp, input_timestamp);
    
    if (strcmp(flag, "-s") == 0) {
        printf("Time difference: %.0f seconds\n", diff);
    } else if (strcmp(flag, "-m") == 0) {
        printf("Time difference: %.2f minutes\n", diff / 60.0);
    } else if (strcmp(flag, "-h") == 0) {
        printf("Time difference: %.2f hours\n", diff / 3600.0);
    } else if (strcmp(flag, "-y") == 0) {
        printf("Time difference: %.6f years\n", diff / (365.25 * 24 * 3600));
    } else {
        printf("Error: Invalid flag\n");
    }
}

void sanctions_command(int current_user) {
    char username[MAX_LOGIN_LEN];
    int limit, confirmation;
    
    printf("Enter username to apply sanctions: ");
    if (scanf("%6s", username) != 1) {
        printf("Error: Invalid input\n");
        return;
    }
    
    int user_index = find_user(username);
    if (user_index == -1) {
        printf("Error: User not found\n");
        return;
    }
    
    printf("Enter command limit: ");
    if (scanf("%d", &limit) != 1 || limit < 0) {
        printf("Error: Invalid limit\n");
        return;
    }
    
    printf("Enter confirmation code (52): ");
    if (scanf("%d", &confirmation) != 1 || confirmation != 52) {
        printf("Error: Invalid confirmation code\n");
        return;
    }
    
    db.users[user_index].command_limit = limit;
    if (save_users()) {
        printf("Sanctions applied to user %s (limit: %d commands)\n", username, limit);
    } else {
        printf("Error: Failed to save sanctions\n");
    }
}

void shell_loop(int user_index) {
    char command[100];
    
    while (1) {
        if (db.users[user_index].commands_used >= db.users[user_index].command_limit) {
            printf("Command limit reached. Session terminated.\n");
            break;
        }
        
        printf("Shell> ");
        if (scanf("%99s", command) != 1) {
            continue;
        }
        
        db.users[user_index].commands_used++;
        
        if (strcmp(command, "time") == 0) {
            show_time();
        } else if (strcmp(command, "date") == 0) {
            show_date();
        } else if (strcmp(command, "howmuch") == 0) {
            howmuch_command();
        } else if (strcmp(command, "logout") == 0) {
            printf("Logging out...\n");
            break;
        } else if (strcmp(command, "sanctions") == 0) {
            sanctions_command(user_index);
        } else {
            printf("Unknown command: %s\n", command);
            printf("Available commands: time, date, howmuch, logout, sanctions\n");
        }
        
        save_users(); // Save after each command to persist command count
    }
}

int main() {
    load_users();
    
    printf("Welcome to Simple Shell\n");
    
    while (1) {
        int choice;
        printf("\n1. Login\n2. Register\n3. Exit\nChoose option: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Error: Invalid input\n");
            continue;
        }
        
        switch (choice) {
            case 1: {
                int user_index = login_user();
                if (user_index != -1) {
                    db.users[user_index].commands_used = 0; // Reset for new session
                    shell_loop(user_index);
                }
                break;
            }
            case 2:
                register_user();
                break;
            case 3:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
    
    return 0;
}