#ifndef FUNCS
#define FUNCS

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_UNDO_OPERATIONS 100

typedef enum {
    SUCCESS = 0,
    ERROR_NULL_POINTER,
    ERROR_MEMORY_ALLOCATION,
    ERROR_INVALID_PARAMETER,
    ERROR_FILE_OPERATION
} StatusCode;

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    unsigned int id;
    char surname[50];
    char name[50];
    char patronymic[50];
    Date birth_date;
    char gender;
    double income;
} Liver;

typedef struct Node {
    Liver* data;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    size_t size;
} LinkedList;

typedef enum {
    OP_ADD,
    OP_DELETE,
    OP_MODIFY
} OperationType;

typedef struct {
    OperationType type;
    Liver* liver;
    Liver* old_data;
    Liver* new_data;
    size_t index;
} UndoOperation;

extern UndoOperation undo_stack[MAX_UNDO_OPERATIONS];
extern int undo_top;
extern int total_modifications;

LinkedList create_list(void);
void erase_list(LinkedList* list);
void delete_list(LinkedList* list);
StatusCode push_back_list(LinkedList* list, Liver* value);
StatusCode push_front_list(LinkedList* list, Liver* value);
Liver* pop_back_list(LinkedList* list);
Liver* pop_front_list(LinkedList* list);
StatusCode insert_at_list(LinkedList* list, size_t index, Liver* value);
StatusCode delete_at_list(LinkedList* list, size_t index);
Liver* get_at_list(const LinkedList* list, size_t index);
int is_equal_list(const LinkedList* l1, const LinkedList* l2);

void push_stack(LinkedList* stack, Liver* value);
Liver* pop_stack(LinkedList* stack);
Liver* peek_stack(const LinkedList* stack);

void enqueue(LinkedList* queue, Liver* value);
Liver* dequeue(LinkedList* queue);
Liver* peek_queue(const LinkedList* queue);

int is_latin_string(const char* str);
Liver* copy_liver(const Liver* src);
long calculate_age_in_days(const Date* date);

StatusCode read_from_file(LinkedList* list, const char* filename);
StatusCode write_to_file(const LinkedList* list, const char* filename);
void insert_sorted_by_age(LinkedList* list, Liver* liver);
void search_residents(const LinkedList* list);
void modify_resident(LinkedList* list);
void delete_resident(LinkedList* list);
void add_resident(LinkedList* list);
void display_residents(const LinkedList* list);
void undo_last_operations(LinkedList* list);
void push_undo_operation(OperationType type, Liver* liver, Liver* old_data, Liver* new_data, size_t index);
int undo_single_operation(LinkedList* list, UndoOperation op);
size_t find_resident_index(const LinkedList* list, unsigned int id);

#endif