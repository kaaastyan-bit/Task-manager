/*
 * TASK MANAGER
 * Author: Your Name
 * GitHub: yourusername/task-manager
 * 
 * Простое консольное приложение для управления задачами
 * с сохранением в файл и сортировкой
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Константы для красивого интерфейса
#define MAX_TASKS 100
#define MAX_TITLE 100
#define MAX_DESC 256
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define RESET   "\x1b[0m"
#define BOLD    "\x1b[1m"

// Приоритеты задач
typedef enum {
    PRIORITY_LOW,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH,
    PRIORITY_URGENT
} Priority;

// Статус задачи
typedef enum {
    STATUS_TODO,
    STATUS_IN_PROGRESS,
    STATUS_DONE,
    STATUS_ARCHIVED
} Status;

// Структура задачи
typedef struct {
    int id;
    char title[MAX_TITLE];
    char description[MAX_DESC];
    Priority priority;
    Status status;
    time_t created_date;
    time_t due_date;
    time_t completed_date;
} Task;

// Структура менеджера задач
typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    int next_id;
    char filename[50];
} TaskManager;

// Цвета для приоритетов
const char* get_priority_color(Priority p) {
    switch(p) {
        case PRIORITY_LOW: return GREEN;
        case PRIORITY_MEDIUM: return BLUE;
        case PRIORITY_HIGH: return YELLOW;
        case PRIORITY_URGENT: return RED;
        default: return RESET;
    }
}

// Текстовое представление приоритета
const char* priority_to_string(Priority p) {
    switch(p) {
        case PRIORITY_LOW: return "Низкий";
        case PRIORITY_MEDIUM: return "Средний";
        case PRIORITY_HIGH: return "Высокий";
        case PRIORITY_URGENT: return "Срочно!";
        default: return "Неизвестно";
    }
}

// Текстовое представление статуса
const char* status_to_string(Status s) {
    switch(s) {
        case STATUS_TODO: return "К выполнению";
        case STATUS_IN_PROGRESS: return "В процессе";
        case STATUS_DONE: return "Готово";
        case STATUS_ARCHIVED: return "В архиве";
        default: return "Неизвестно";
    }
}

// Инициализация менеджера
void init_manager(TaskManager *manager, const char *filename) {
    manager->task_count = 0;
    manager->next_id = 1;
    strcpy(manager->filename, filename);
    
    // Пытаемся загрузить из файла
    FILE *file = fopen(filename, "rb");
    if (file) {
        fread(&manager->task_count, sizeof(int), 1, file);
        fread(&manager->next_id, sizeof(int), 1, file);
        fread(manager->tasks, sizeof(Task), manager->task_count, file);
        fclose(file);
        printf(GREEN "✓ Загружено %d задач из файла\n" RESET, manager->task_count);
    } else {
        printf("🆕 Создан новый список задач\n");
    }
}

// Сохранение в файл
void save_tasks(TaskManager *manager) {
    FILE *file = fopen(manager->filename, "wb");
    if (!file) {
        printf(RED "Ошибка сохранения в файл!\n" RESET);
        return;
    }
    
    fwrite(&manager->task_count, sizeof(int), 1, file);
    fwrite(&manager->next_id, sizeof(int), 1, file);
    fwrite(manager->tasks, sizeof(Task), manager->task_count, file);
    fclose(file);
    
    printf(GREEN "✓ Задачи сохранены\n" RESET);
}

// Добавление новой задачи
void add_task(TaskManager *manager) {
    if (manager->task_count >= MAX_TASKS) {
        printf(RED "Достигнут лимит задач!\n" RESET);
        return;
    }
    
    Task *task = &manager->tasks[manager->task_count];
    
    // Очистка экрана
    system("clear || cls");
    printf(BOLD "\n=== ДОБАВЛЕНИЕ НОВОЙ ЗАДАЧИ ===\n" RESET);
    
    task->id = manager->next_id++;
    task->created_date = time(NULL);
    task->status = STATUS_TODO;
    
    printf("Введите название задачи: ");
    fgets(task->title, MAX_TITLE, stdin);
    task->title[strcspn(task->title, "\n")] = 0;
    
    printf("Введите описание задачи: ");
    fgets(task->description, MAX_DESC, stdin);
    task->description[strcspn(task->description, "\n")] = 0;
    
    printf("\nВыберите приоритет:\n");
    printf("1. Низкий\n");
    printf("2. Средний\n");
    printf("3. Высокий\n");
    printf("4. Срочно\n");
    printf("Ваш выбор: ");
    
    int choice;
    scanf("%d", &choice);
    getchar(); // Очистка буфера
    
    switch(choice) {
        case 1: task->priority = PRIORITY_LOW; break;
        case 2: task->priority = PRIORITY_MEDIUM; break;
        case 3: task->priority = PRIORITY_HIGH; break;
        case 4: task->priority = PRIORITY_URGENT; break;
        default: task->priority = PRIORITY_MEDIUM;
    }
    
    // Дедлайн (опционально)
    printf("\nЗадать дедлайн? (дней от сегодня, 0 - пропустить): ");
    int days;
    scanf("%d", &days);
    getchar();
    
    if (days > 0) {
        task->due_date = time(NULL) + days * 24 * 60 * 60;
    } else {
        task->due_date = 0;
    }
    
    task->completed_date = 0;
    manager->task_count++;
    
    printf(GREEN "\n✓ Задача успешно добавлена!\n" RESET);
    save_tasks(manager);
    
    printf("\nНажмите Enter для продолжения...");
    getchar();
}

// Вывод одной задачи
void print_task(Task *task, int show_details) {
    const char *priority_color = get_priority_color(task->priority);
    char date_str[26];
    struct tm *tm_info;
    
    printf("%s[ID: %d]%s ", BOLD, task->id, RESET);
    printf("%s%s%s", priority_color, priority_to_string(task->priority), RESET);
    printf(" | %s", status_to_string(task->status));
    printf("\n   " BOLD "📌 %s" RESET, task->title);
    
    if (show_details) {
        printf("\n   📝 %s", task->description);
        
        if (task->due_date > 0) {
            tm_info = localtime(&task->due_date);
            strftime(date_str, sizeof(date_str), "%d.%m.%Y", tm_info);
            printf("\n   ⏰ Дедлайн: %s", date_str);
        }
        
        tm_info = localtime(&task->created_date);
        strftime(date_str, sizeof(date_str), "%d.%m.%Y", tm_info);
        printf("\n   📅 Создано: %s", date_str);
        
        if (task->completed_date > 0) {
            tm_info = localtime(&task->completed_date);
            strftime(date_str, sizeof(date_str), "%d.%m.%Y", tm_info);
            printf("\n   ✅ Завершено: %s", date_str);
        }
    }
    printf("\n");
}

// Функция сравнения для сортировки (по приоритету и статусу)
int compare_tasks(const void *a, const void *b) {
    Task *task_a = (Task*)a;
    Task *task_b = (Task*)b;
    
    // Сначала активные задачи (TODO и IN_PROGRESS)
    int active_a = (task_a->status == STATUS_TODO || task_a->status == STATUS_IN_PROGRESS);
    int active_b = (task_b->status == STATUS_TODO || task_b->status == STATUS_IN_PROGRESS);
    
    if (active_a != active_b) {
        return active_b - active_a;
    }
    
    // Затем по приоритету (срочные выше)
    return task_b->priority - task_a->priority;
}

// Просмотр всех задач
void list_tasks(TaskManager *manager) {
    if (manager->task_count == 0) {
        printf(YELLOW "📭 Нет задач. Добавьте первую!\n" RESET);
        return;
    }
    
    // Сортировка задач
    qsort(manager->tasks, manager->task_count, sizeof(Task), compare_tasks);
    
    system("clear || cls");
    printf(BOLD "\n========== ВСЕ ЗАДАЧИ ==========\n" RESET);
    
    int active_count = 0;
    int done_count = 0;
    
    for (int i = 0; i < manager->task_count; i++) {
        if (manager->tasks[i].status == STATUS_DONE || 
            manager->tasks[i].status == STATUS_ARCHIVED) {
            done_count++;
            continue;
        }
        
        printf("\n");
        print_task(&manager->tasks[i], 0);
        active_count++;
    }
    
    printf(BOLD "\n📊 Статистика:\n" RESET);
    printf("Активных задач: %d\n", active_count);
    printf("Завершенных: %d\n", done_count);
    printf("Всего: %d\n", manager->task_count);
    
    printf("\nНажмите Enter для продолжения...");
    getchar();
}

// Изменение статуса задачи
void update_task_status(TaskManager *manager) {
    int id;
    printf("Введите ID задачи: ");
    scanf("%d", &id);
    getchar();
    
    // Поиск задачи
    Task *task = NULL;
    for (int i = 0; i < manager->task_count; i++) {
        if (manager->tasks[i].id == id) {
            task = &manager->tasks[i];
            break;
        }
    }
    
    if (!task) {
        printf(RED "Задача с ID %d не найдена!\n" RESET, id);
        return;
    }
    
    printf("\nТекущая задача:\n");
    print_task(task, 1);
    
    printf("\nВыберите новый статус:\n");
    printf("1. К выполнению\n");
    printf("2. В процессе\n");
    printf("3. Готово\n");
    printf("4. В архив\n");
    printf("Ваш выбор: ");
    
    int choice;
    scanf("%d", &choice);
    getchar();
    
    Status old_status = task->status;
    
    switch(choice) {
        case 1: task->status = STATUS_TODO; break;
        case 2: task->status = STATUS_IN_PROGRESS; break;
        case 3: 
            task->status = STATUS_DONE;
            task->completed_date = time(NULL);
            break;
        case 4: task->status = STATUS_ARCHIVED; break;
        default: 
            printf(RED "Неверный выбор!\n" RESET);
            return;
    }
    
    if (old_status == STATUS_DONE && task->status != STATUS_DONE) {
        task->completed_date = 0; // Сбрасываем дату завершения
    }
    
    printf(GREEN "✓ Статус задачи обновлен!\n" RESET);
    save_tasks(manager);
}

// Поиск задач
void search_tasks(TaskManager *manager) {
    char query[MAX_TITLE];
    printf("Введите текст для поиска: ");
    fgets(query, MAX_TITLE, stdin);
    query[strcspn(query, "\n")] = 0;
    
    if (strlen(query) == 0) return;
    
    printf(BOLD "\nРезультаты поиска: \"%s\"\n" RESET, query);
    
    int found = 0;
    for (int i = 0; i < manager->task_count; i++) {
        if (strstr(manager->tasks[i].title, query) || 
            strstr(manager->tasks[i].description, query)) {
            printf("\n");
            print_task(&manager->tasks[i], 1);
            found++;
        }
    }
    
    if (found == 0) {
        printf(YELLOW "Ничего не найдено\n" RESET);
    } else {
        printf(GREEN "Найдено задач: %d\n" RESET, found);
    }
    
    printf("\nНажмите Enter для продолжения...");
    getchar();
}

// Удаление задачи
void delete_task(TaskManager *manager) {
    int id;
    printf("Введите ID задачи для удаления: ");
    scanf("%d", &id);
    getchar();
    
    int index = -1;
    for (int i = 0; i < manager->task_count; i++) {
        if (manager->tasks[i].id == id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf(RED "Задача не найдена!\n" RESET);
        return;
    }
    
    printf("\nВы уверены? (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'y' || confirm == 'Y') {
        // Сдвигаем все задачи после удаляемой
        for (int i = index; i < manager->task_count - 1; i++) {
            manager->tasks[i] = manager->tasks[i + 1];
        }
        manager->task_count--;
        printf(GREEN "✓ Задача удалена\n" RESET);
        save_tasks(manager);
    }
}

// Статистика и аналитика
void show_statistics(TaskManager *manager) {
    system("clear || cls");
    printf(BOLD "\n========== СТАТИСТИКА ==========\n" RESET);
    
    int stats[4][4] = {0}; // [priority][status]
    
    for (int i = 0; i < manager->task_count; i++) {
        stats[manager->tasks[i].priority][manager->tasks[i].status]++;
    }
    
    printf("\n" BOLD "Распределение задач:\n" RESET);
    printf("%-12s | %-12s | %-12s | %-12s | %-12s\n", 
           "Приоритет", "К выполнению", "В процессе", "Готово", "В архиве");
    printf("------------------------------------------------------------------------\n");
    
    for (int p = 0; p < 4; p++) {
        printf("%-12s | %-12d | %-12d | %-12d | %-12d\n",
               priority_to_string(p),
               stats[p][STATUS_TODO],
               stats[p][STATUS_IN_PROGRESS],
               stats[p][STATUS_DONE],
               stats[p][STATUS_ARCHIVED]);
    }
    
    printf("\n" BOLD "Срочные задачи:\n" RESET);
    time_t now = time(NULL);
    int urgent = 0;
    
    for (int i = 0; i < manager->task_count; i++) {
        if (manager->tasks[i].due_date > 0 && 
            manager->tasks[i].due_date < now + 7*24*60*60 &&
            manager->tasks[i].status != STATUS_DONE &&
            manager->tasks[i].status != STATUS_ARCHIVED) {
            
            if (!urgent) printf("\n");
            print_task(&manager->tasks[i], 1);
            urgent++;
        }
    }
    
    if (urgent == 0) {
        printf(GREEN "Нет срочных задач\n" RESET);
    }
    
    printf("\nНажмите Enter для продолжения...");
    getchar();
}

// Главное меню
void show_menu() {
    system("clear || cls");
    printf(BOLD "\n╔════════════════════════════════╗\n" RESET);
    printf(BOLD "║      TASK MANAGER v1.0         ║\n" RESET);
    printf(BOLD "╠════════════════════════════════╣\n" RESET);
    printf(BOLD "║" RESET " 1. 📋 Показать все задачи     " BOLD "║\n" RESET);
    printf(BOLD "║" RESET " 2. ➕ Добавить задачу          " BOLD "║\n" RESET);
    printf(BOLD "║" RESET " 3. ✏️ Изменить статус         " BOLD "║\n" RESET);
    printf(BOLD "║" RESET " 4. 🔍 Поиск задач             " BOLD "║\n" RESET);
    printf(BOLD "║" RESET " 5. ❌ Удалить задачу          " BOLD "║\n" RESET);
    printf(BOLD "║" RESET " 6. 📊 Статистика              " BOLD "║\n" RESET);
    printf(BOLD "║" RESET " 7. 💾 Сохранить               " BOLD "║\n" RESET);
    printf(BOLD "║" RESET " 0. 🚪 Выход                   " BOLD "║\n" RESET);
    printf(BOLD "╚════════════════════════════════╝\n" RESET);
    printf("Выберите действие: ");
}

int main() {
    TaskManager manager;
    init_manager(&manager, "tasks.dat");
    
    int choice;
    do {
        show_menu();
        scanf("%d", &choice);
        getchar(); // Очистка буфера
        
        switch(choice) {
            case 1:
                list_tasks(&manager);
                break;
            case 2:
                add_task(&manager);
                break;
            case 3:
                update_task_status(&manager);
                break;
            case 4:
                search_tasks(&manager);
                break;
            case 5:
                delete_task(&manager);
                break;
            case 6:
                show_statistics(&manager);
                break;
            case 7:
                save_tasks(&manager);
                printf("\nНажмите Enter для продолжения...");
                getchar();
                break;
            case 0:
                printf(GREEN "\nДо свидания! Задачи сохранены.\n" RESET);
                save_tasks(&manager);
                break;
            default:
                printf(RED "Неверный выбор!\n" RESET);
                printf("\nНажмите Enter для продолжения...");
                getchar();
        }
    } while(choice != 0);
    
    return 0;
}