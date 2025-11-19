#include "funcs.h"

UndoOperation undo_stack[MAX_UNDO_OPERATIONS];
int undo_top = -1;
int total_modifications = 0;

LinkedList create_list(void) {
    LinkedList list;
    list.head = NULL;
    list.tail = NULL;
    list.size = 0;
    return list;
}

void erase_list(LinkedList* list) {
    if (list == NULL) {
        return;
    }

    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        if (current->data != NULL) {
            free(current->data);
        }
        free(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void delete_list(LinkedList* list) {
    if (list == NULL) {
        return;
    }
    erase_list(list);
}

StatusCode push_back_list(LinkedList* list, Liver* value) {
    if (list == NULL || value == NULL) {
        return ERROR_NULL_POINTER;
    }

    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    new_node->data = value;
    new_node->next = NULL;
    new_node->prev = list->tail;

    if (list->tail != NULL) {
        list->tail->next = new_node;
    }
    else {
        list->head = new_node;
    }

    list->tail = new_node;
    list->size++;
    return SUCCESS;
}

StatusCode push_front_list(LinkedList* list, Liver* value) {
    if (list == NULL || value == NULL) {
        return ERROR_NULL_POINTER;
    }

    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    new_node->data = value;
    new_node->prev = NULL;
    new_node->next = list->head;

    if (list->head != NULL) {
        list->head->prev = new_node;
    }
    else {
        list->tail = new_node;
    }

    list->head = new_node;
    list->size++;
    return SUCCESS;
}

Liver* pop_back_list(LinkedList* list) {
    if (list == NULL || list->tail == NULL) {
        return NULL;
    }

    Node* last_node = list->tail;
    Liver* data = last_node->data;

    if (list->head == list->tail) {
        list->tail = NULL;
        list->head = NULL;
    }
    else {
        list->tail = last_node->prev;
        list->tail->next = NULL;
    }

    free(last_node);
    list->size--;
    return data;
}

Liver* pop_front_list(LinkedList* list) {
    if (list == NULL ||list->head == NULL) {
        return NULL;
    }

    Node* first_node = list->head;
    Liver* data = first_node->data;

    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    }
    else {
        list->head = first_node->next;
        list->head->prev = NULL;
    }

    free(first_node);
    list->size--;
    return data;
}

StatusCode insert_at_list(LinkedList* list, size_t index, Liver* value) {
    if (list == NULL || value == NULL) {
        return ERROR_NULL_POINTER;
    }
    if (index > list->size) {
        return ERROR_INVALID_PARAMETER;
    }

    if (index == 0) {
        return push_front_list(list, value);
    }
    if (index == list->size) {
        return push_back_list(list, value);
    }

    Node* current = list->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }

    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    new_node->data = value;

    new_node->prev = current->prev;
    new_node->next = current;
    current->prev->next = new_node;
    current->prev = new_node;
    list->size++;
    return SUCCESS;
}

StatusCode delete_at_list(LinkedList* list, size_t index) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }
    if (index >= list->size) {
        return ERROR_INVALID_PARAMETER;
    }

    if (index == 0) {
        Liver* data = pop_front_list(list);
        if (data != NULL) {
            free(data);
        }
        return SUCCESS;
    }

    if (index == list->size - 1) {
        Liver* data = pop_back_list(list);
        if (data != NULL) {
            free(data);
        }
        return SUCCESS;
    }

    Node* current = list->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }

    current->prev->next = current->next;
    current->next->prev = current->prev;

    if (current->data != NULL) {
        free(current->data);
    }
    free(current);
    list->size--;
    return SUCCESS;
}

Liver* get_at_list(const LinkedList* list, size_t index) {
    if (list == NULL || index >= list->size) {
        return NULL;
    }

    Node* current = list->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
}

int is_equal_list(const LinkedList* l1, const LinkedList* l2) {
    if (l1 == NULL && l2 == NULL) {
        return 1;
    }
    if (l1 == NULL || l2 == NULL) {
        return 0;
    }
    if (l1->size != l2->size) {
        return 0;
    }
    if (l1->head == NULL && l2->head == NULL) {
        return 1;
    }

    Node* node1 = l1->head;
    Node* node2 = l2->head;

    while (node1 != NULL && node2 != NULL) {
        Liver* liver1 = node1->data;
        Liver* liver2 = node2->data;

        if (liver1 == NULL && liver2 == NULL) {
            node1 = node1->next;
            node2 = node2->next;
            continue;
        }
        else if (liver1 == NULL || liver2 == NULL) {
            return 0;
        }
        else {
            if (liver1->id != liver2->id) {
                return 0;
            }
            if (strcmp(liver1->surname, liver2->surname) != 0) {
                return 0;
            }
            if (strcmp(liver1->name, liver2->name) != 0) {
                return 0;
            }
            if (strcmp(liver1->patronymic, liver2->patronymic) != 0) {
                return 0;
            }
            if (liver1->birth_date.day != liver2->birth_date.day || liver1->birth_date.month != liver2->birth_date.month || liver1->birth_date.year != liver2->birth_date.year) {
                return 0;
            } 
            if (liver1->gender != liver2->gender) {
                return 0;
            }
            if (liver1->income != liver2->income) {
                return 0;
            }
        }
        node1 = node1->next;
        node2 = node2->next;
    }
    return 1;
}

void push_stack(LinkedList* stack, Liver* value) {
    push_back_list(stack, value);
}

Liver* pop_stack(LinkedList* stack) {
    return pop_back_list(stack);
}

Liver* peek_stack(const LinkedList* stack) {
    if (stack == NULL || stack->tail == NULL) {
        return NULL;
    }
    return stack->tail->data;
}

void enqueue(LinkedList* queue, Liver* value) {
    push_back_list(queue, value);
}

Liver* dequeue(LinkedList* queue) {
    return pop_front_list(queue);
}

Liver* peek_queue(const LinkedList* queue) {
    if (queue == NULL || queue->head == NULL) {
        return NULL;
    }
    return queue->head->data;
}

int is_latin_string(const char* str) {
    if (str == NULL) {
        return 0;
    }

    if (strlen(str) == 0) {
        return 1;
    }

    for (size_t i = 0; i < strlen(str); i++) {
        if (!isalpha(str[i])) {
            return 0;
        }
    }
    return 1;
}

Liver* copy_liver(const Liver* src) {
    if (src == NULL) {
        return NULL;
    }

    Liver* copy = (Liver*)malloc(sizeof(Liver));
    if (copy == NULL) {
        return NULL;
    }

    copy->id = src->id;
    copy->birth_date = src->birth_date;
    copy->gender = src->gender;
    copy->income = src->income;
    strcpy(copy->surname, src->surname);
    strcpy(copy->name, src->name);
    strcpy(copy->patronymic, src->patronymic);
    return copy;
}

long calculate_age_in_days(const Date* date) {
    if (date == NULL) {
        return -1;
    }
    
    time_t current_time = time(NULL);
    if (current_time == -1) {
        return -1;
    }
    struct tm birth_tm = {0};
    
    birth_tm.tm_year = date->year - 1900;
    birth_tm.tm_mon = date->month - 1;
    birth_tm.tm_mday = date->day;
    birth_tm.tm_hour = 12;
    birth_tm.tm_min = 0;
    birth_tm.tm_sec = 0;
    birth_tm.tm_isdst = -1;
    
    time_t birth_time = mktime(&birth_tm);
    if (birth_time == -1) {
        return -1;
    }
    
    double seconds_diff = difftime(current_time, birth_time);
    long days = (long)(seconds_diff / (60 * 60 * 24));
    return days;
}

StatusCode read_from_file(LinkedList* list, const char* filename) {
    if (list == NULL || filename == NULL) {
        return ERROR_NULL_POINTER;
    }
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return ERROR_FILE_OPERATION;
    }
    
    char line[256];
    int loaded_count = 0;
    while (fgets(line, sizeof(line), file)) {
        if (strlen(line) == 0 || line[0] == '\n') {
            continue;
        }
        
        Liver* liver = (Liver*)malloc(sizeof(Liver));
        if (liver == NULL) {
            fclose(file);
            return ERROR_MEMORY_ALLOCATION;
        }
        
        int parsed = sscanf(line, "%u %49s %49s %49s %d.%d.%d %c %lf", &liver->id, liver->surname, liver->name, liver->patronymic, 
                           &liver->birth_date.day, &liver->birth_date.month, &liver->birth_date.year, &liver->gender, &liver->income);
        
        if (parsed != 9) {
            free(liver);
            continue;
        }
        
        if (!is_latin_string(liver->surname) || strlen(liver->surname) == 0 || !is_latin_string(liver->name) || strlen(liver->name) == 0 ||
            (!is_latin_string(liver->patronymic) && strlen(liver->patronymic) > 0) || (liver->gender != 'M' && liver->gender != 'W') ||
            liver->income < 0 || liver->birth_date.day < 1 || liver->birth_date.day > 31 || liver->birth_date.month < 1 || liver->birth_date.month > 12 ||
            liver->birth_date.year < 1900 || liver->birth_date.year > 2100) {
            free(liver);
            continue;
        }
        insert_sorted_by_age(list, liver);
        loaded_count++;
    }
    fclose(file);
    return SUCCESS;
}

StatusCode write_to_file(const LinkedList* list, const char* filename) {
    if (list == NULL || filename == NULL) {
        return ERROR_NULL_POINTER;
    }

    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        return ERROR_FILE_OPERATION;
    }

    Node* current = list->head;
    while (current != NULL) {
        Liver* liver = current->data;
        int written = fprintf(file, "%u %s %s %s %02d.%02d.%04d %c %.2lf\n", liver->id, liver->surname, liver->name, liver->patronymic, 
                            liver->birth_date.day, liver->birth_date.month, liver->birth_date.year, liver->gender, liver->income);
        
        if (written < 0) {
            fclose(file);
            return ERROR_FILE_OPERATION;
        }
        current = current->next;
    }
    fclose(file);
    return SUCCESS;
}

void insert_sorted_by_age(LinkedList* list, Liver* liver) {
    if (list == NULL || liver == NULL) {
        return;
    }
    
    if (list->size == 0) {
        push_back_list(list, liver);
        return;
    }
    
    Node* current = list->head;
    size_t index = 0;
    long new_age = calculate_age_in_days(&liver->birth_date);
    
    while (current != NULL) {
        long current_age = calculate_age_in_days(&current->data->birth_date);
        if (new_age > current_age) {
            if (index == 0) {
                push_front_list(list, liver);
            }
            else {
                insert_at_list(list, index, liver);
            }
            return;
        }
        current = current->next;
        index++;
    }
    push_back_list(list, liver);
}

void search_residents(const LinkedList* list) {
    if (list == NULL || list->head == NULL) {
        return;
    }
    
    char surname[50] = "";
    char name[50] = "";
    char gender = '\0';
    double min_income = -1.0;

    printf("Last name (Enter to skip): ");
    fgets(surname, sizeof(surname), stdin);
    surname[strcspn(surname, "\n")] = '\0';
    
    printf("Name (Enter to skip): ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    
    printf("Gender (M/W, Enter to skip): ");
    char gender_str[10];
    fgets(gender_str, sizeof(gender_str), stdin);
    if (strlen(gender_str) > 1) {
        gender = gender_str[0];
    }
    
    printf("Minimum Income (Enter to skip): ");
    char income_str[20];
    fgets(income_str, sizeof(income_str), stdin);
    if (strlen(income_str) > 1) {
        min_income = atof(income_str);
    }
    
    printf("\nFound residents:\n");
    Node* current = list->head;
    int found_count = 0;
    
    while (current != NULL) {
        Liver* liver = current->data;
        int matches = 1;
        
        if (strlen(surname) > 0 && strcmp(liver->surname, surname) != 0) {
            matches = 0;
        }
        if (matches && strlen(name) > 0 && strcmp(liver->name, name) != 0) {
            matches = 0;
        }
        if (matches && gender != '\0' && liver->gender != gender) {
            matches = 0;
        }
        if (matches && min_income >= 0 && liver->income < min_income) {
            matches = 0;
        }
        
        if (matches) {
            printf("%u. %s %s %s (%02d.%02d.%04d, %c, %.2lf)\n", liver->id, liver->surname, liver->name, liver->patronymic, liver->birth_date.day,
                   liver->birth_date.month, liver->birth_date.year, liver->gender, liver->income);
            found_count++;
        }
        current = current->next;
    }
    
    if (found_count == 0) {
        printf("Residents not found.\n");
    }
}

void modify_resident(LinkedList* list) {
    if (list == NULL || list->head == NULL) {
        return;
    }
    
    printf("Enter the resident ID to change: ");
    unsigned int id;
    scanf("%u", &id);
    
    Node* current = list->head;
    size_t index = 0;
    while (current != NULL) {
        if (current->data->id == id) {
            Liver* liver = current->data;
            printf("\nCurrent data:\n");
            printf("Last name: %s\n", liver->surname);
            printf("Name: %s\n", liver->name);
            printf("Patronymic: %s\n", liver->patronymic);
            printf("Date of birth: %02d.%02d.%04d\n", liver->birth_date.day, liver->birth_date.month, liver->birth_date.year);
            printf("Gender: %c\n", liver->gender);
            printf("Income: %.2lf\n", liver->income);
            
            Liver* old_data = copy_liver(liver);
            printf("\nEnter new data:\n");
            
            char surname[50], name[50], patronymic[50];
            int day, month, year;
            char gender;
            double income;
            
            printf("Last name: ");
            scanf("%49s", surname);
            printf("Name: ");
            scanf("%49s", name);
            printf("Patronymic: ");
            scanf("%49s", patronymic);
            printf("Date of birth (dd mm yyyy): ");
            scanf("%d %d %d", &day, &month, &year);
            printf("Gender (M/W): ");
            scanf(" %c", &gender);
            printf("Income: ");
            scanf("%lf", &income);
            
            if (!is_latin_string(surname) || strlen(surname) == 0) {
                free(old_data);
                return;
            }
            if (!is_latin_string(name) || strlen(name) == 0) {
                free(old_data);
                return;
            }
            if (!is_latin_string(patronymic)) {
                free(old_data);
                return;
            }
            if (gender != 'M' && gender != 'W') {
                free(old_data);
                return;
            }
            if (income < 0) {
                free(old_data);
                return;
            }
            if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1900 || year > 2100) {
                free(old_data);
                return;
            }
            
            Liver* new_data = copy_liver(liver);
            strcpy(liver->surname, surname);
            strcpy(liver->name, name);
            strcpy(liver->patronymic, patronymic);
            liver->birth_date.day = day;
            liver->birth_date.month = month;
            liver->birth_date.year = year;
            liver->gender = gender;
            liver->income = income;
            
            strcpy(new_data->surname, surname);
            strcpy(new_data->name, name);
            strcpy(new_data->patronymic, patronymic);
            new_data->birth_date.day = day;
            new_data->birth_date.month = month;
            new_data->birth_date.year = year;
            new_data->gender = gender;
            new_data->income = income;
            
            push_undo_operation(OP_MODIFY, NULL, old_data, new_data, index);
            return;
        }
        current = current->next;
        index++;
    }
}

void delete_resident(LinkedList* list) {
    if (list == NULL || list->head == NULL) {
        return;
    }
    
    printf("Enter the resident ID to delete: ");
    unsigned int id;
    scanf("%u", &id);
    
    for (size_t i = 0; i < list->size; i++) {
        Liver* liver = get_at_list(list, i);
        if (liver->id == id) {
            Liver* liver_copy = copy_liver(liver);
            delete_at_list(list, i);
            push_undo_operation(OP_DELETE, liver_copy, NULL, NULL, i);
            return;
        }
    }
}

void add_resident(LinkedList* list) {
    if (list == NULL) {
        return;
    }
    
    Liver* new_liver = (Liver*)malloc(sizeof(Liver));
    if (new_liver == NULL) {
        return;
    }
    
    printf("\nNew resident details:\n");
    printf("ID: ");
    scanf("%u", &new_liver->id);
    printf("Last name: ");
    scanf("%49s", new_liver->surname);
    printf("Name: ");
    scanf("%49s", new_liver->name);
    printf("Patronymic: ");
    scanf("%49s", new_liver->patronymic);
    printf("Date of birth (dd mm yyyy): ");
    scanf("%d %d %d", &new_liver->birth_date.day, &new_liver->birth_date.month, &new_liver->birth_date.year);
    printf("Gender (M/W): ");
    scanf(" %c", &new_liver->gender);
    printf("Income: ");
    scanf("%lf", &new_liver->income);
    
    if (!is_latin_string(new_liver->surname) || strlen(new_liver->surname) == 0 || !is_latin_string(new_liver->name) || strlen(new_liver->name) == 0 ||
        !is_latin_string(new_liver->patronymic) || (new_liver->gender != 'M' && new_liver->gender != 'W') || new_liver->income < 0) {
        free(new_liver);
        return;
    }
    
    size_t index = list->size;
    insert_sorted_by_age(list, new_liver);
    push_undo_operation(OP_ADD, copy_liver(new_liver), NULL, NULL, index);
}

void display_residents(const LinkedList* list) {
    if (list == NULL || list->head == NULL) {
        return;
    }
    
    printf("Total inhabitants: %zu\n\n", list->size);
    Node* current = list->head;
    int number = 1;
    
    while (current != NULL) {
        Liver* liver = current->data;
        printf("%d. ID: %u\n", number, liver->id);
        printf("   Full name: %s %s %s\n", liver->surname, liver->name, liver->patronymic);
        printf("   Date of birth: %02d.%02d.%04d\n", liver->birth_date.day, liver->birth_date.month, liver->birth_date.year);
        printf("   Gender: %c, Income: %.2lf\n", liver->gender, liver->income);
        printf("   Age (in days): %ld\n\n", calculate_age_in_days(&liver->birth_date));
        number++;
        current = current->next;
    }
}

void push_undo_operation(OperationType type, Liver* liver, Liver* old_data, Liver* new_data, size_t index) {
    if (undo_top >= MAX_UNDO_OPERATIONS - 1) {
        return;
    }
    
    undo_top++;
    undo_stack[undo_top].type = type;
    undo_stack[undo_top].liver = liver;
    undo_stack[undo_top].old_data = old_data;
    undo_stack[undo_top].new_data = new_data;
    undo_stack[undo_top].index = index;
    total_modifications++;
}

int undo_single_operation(LinkedList* list, UndoOperation op) {
    switch (op.type) {
        case OP_ADD:
            if (op.index < list->size && get_at_list(list, op.index)->id == op.liver->id) {
                delete_at_list(list, op.index);
            }
            else {
                size_t current_index = find_resident_index(list, op.liver->id);
                if (current_index != (size_t)-1) {
                    delete_at_list(list, current_index);
                }
            }
            if (op.liver != NULL) {
                free(op.liver);
            }
            break;
            
        case OP_DELETE:
            if (op.index <= list->size) {
                insert_at_list(list, op.index, op.liver);
            }
            else {
                push_back_list(list, op.liver);
            }
            break;
            
        case OP_MODIFY:
            if (op.old_data != NULL && op.new_data != NULL) {
                Liver* current = get_at_list(list, op.index);
                if (current != NULL && current->id == op.new_data->id) {
                    *current = *op.old_data;
                }
                free(op.old_data);
                free(op.new_data);
            }
            break;
            
        default:
            return 0;
    }
    return 1;
}

void undo_last_operations(LinkedList* list) {
    if (list == NULL) {
        return;
    }
    if (total_modifications == 0) {
        return;
    }
    if (undo_top < 0) {
        return;
    }
    
    int operations_to_undo = undo_top + 1;
    int successfully_undone = 0;
    for (int i = 0; i < operations_to_undo && undo_top >= 0; i++) {
        UndoOperation op = undo_stack[undo_top];
        undo_top--;
        if (undo_single_operation(list, op)) {
            successfully_undone++;
        }
    }
    total_modifications = 0;
}

size_t find_resident_index(const LinkedList* list, unsigned int id) {
    if (list == NULL) {
        return (size_t)-1;
    }
    
    Node* current = list->head;
    size_t index = 0;
    while (current != NULL) {
        if (current->data->id == id) {
            return index;
        }
        current = current->next;
        index++;
    }
    return (size_t)-1;
}