#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_HISTORY 100

typedef struct {
    char name[80];
    DWORD exit_code;
    double seconds;
    int success;
} TaskRecord;

static TaskRecord history[MAX_HISTORY];
static int history_count = 0;

void print_header(void) {
    printf("\n");
    printf("============================================\n");
    printf("       TASKMASTER - VAZIFALAR MENEDJERI\n");
    printf("============================================\n");
}

void show_menu(void) {
    printf("\n[1] Sana va vaqtni ko'rsatish\n");
    printf("[2] Joriy papkani ko'rsatish\n");
    printf("[3] Papkadagi fayllarni ko'rsatish\n");
    printf("[4] Tizim ma'lumotlarini ko'rsatish\n");
    printf("[5] Matn chiqarish\n");
    printf("[6] Vazifalar tarixini ko'rish\n");
    printf("[0] Dasturdan chiqish\n");
    printf("--------------------------------------------\n");
    printf("Tanlovingiz: ");
}

void add_record(const char *name, DWORD code, double seconds) {
    if (history_count >= MAX_HISTORY) {
        printf("Tarix limiti to'ldi!\n");
        return;
    }

    strcpy(history[history_count].name, name);
    history[history_count].exit_code = code;
    history[history_count].seconds = seconds;
    history[history_count].success = (code == 0);
    history_count++;
}

void show_history(void) {
    printf("\n========== VAZIFALAR TARIXI ==========\n");

    if (history_count == 0) {
        printf("Hali vazifa bajarilmagan.\n");
        return;
    }

    for (int i = 0; i < history_count; i++) {
        printf("%d. %-22s | Holat: %s | Kod: %lu | Vaqt: %.3f s\n",
               i + 1,
               history[i].name,
               history[i].success ? "Muvaffaqiyatli" : "Xatolik",
               (unsigned long)history[i].exit_code,
               history[i].seconds);
    }
}

void run_task(const char *label, const char *command) {
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));

    si.cb = sizeof(si);

    char cmdline[1000];

    snprintf(cmdline, sizeof(cmdline),
             "cmd.exe /C %s", command);

    printf("\nVazifa ishga tushmoqda: %s\n", label);

    ULONGLONG start = GetTickCount64();

    BOOL result = CreateProcessA(
        NULL,
        cmdline,
        NULL,
        NULL,
        FALSE,
        CREATE_NEW_CONSOLE,
        NULL,
        NULL,
        &si,
        &pi
    );

    if (!result) {
        printf("Jarayon yaratishda xato! Kod: %lu\n",
               (unsigned long)GetLastError());
        return;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);

    DWORD exit_code;
    GetExitCodeProcess(pi.hProcess, &exit_code);

    ULONGLONG end = GetTickCount64();
    double elapsed = (double)(end - start) / 1000.0;

    add_record(label, exit_code, elapsed);

    printf("\n[Vazifa yakunlandi] %s\n", label);
    printf("Jarayon PID: %lu\n", (unsigned long)pi.dwProcessId);
    printf("Chiqish kodi: %lu\n", (unsigned long)exit_code);
    printf("Holat: %s\n",
           exit_code == 0 ? "Muvaffaqiyatli" : "Xatolik");
    printf("Bajarilish vaqti: %.3f sekund\n", elapsed);

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

int main(void) {
    int choice;
    char text[200];
    char command[500];

    print_header();

    while (1) {
        show_menu();

        if (scanf("%d", &choice) != 1) {
            printf("Noto'g'ri kiritish!\n");
            break;
        }

        switch (choice) {
            case 1:
                run_task("Sana va vaqt", "date /T & time /T");
                break;

            case 2:
                run_task("Joriy papka", "cd");
                break;

            case 3:
                run_task("Fayllar ro'yxati", "dir");
                break;

            case 4:
                run_task("Tizim ma'lumotlari", "systeminfo");
                break;

            case 5: {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}

                printf("Chiqariladigan matnni kiriting: ");

                if (fgets(text, sizeof(text), stdin) == NULL) {
                    printf("Matn o'qilmadi.\n");
                    break;
                }

                text[strcspn(text, "\n")] = '\0';

                snprintf(command, sizeof(command),
                         "echo %s", text);

                run_task("Echo matn", command);
                break;
            }

            case 6:
                show_history();
                break;

            case 0:
                printf("TaskMaster'dan foydalanilganingiz uchun rahmat!\n");
                return 0;

            default:
                printf("Bunday tanlov yo'q!\n");
        }
    }

    return 0;
}

