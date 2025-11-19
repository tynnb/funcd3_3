#include "funcs.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Вспомогательная функция для создания тестового жителя
Liver* create_test_liver(unsigned int id, const char* surname, const char* name, 
                        const char* patronymic, int day, int month, int year, 
                        char gender, double income) {
    Liver* liver = (Liver*)malloc(sizeof(Liver));
    if (liver == NULL) return NULL;
    
    liver->id = id;
    strcpy(liver->surname, surname);
    strcpy(liver->name, name);
    strcpy(liver->patronymic, patronymic);
    liver->birth_date.day = day;
    liver->birth_date.month = month;
    liver->birth_date.year = year;
    liver->gender = gender;
    liver->income = income;
    
    return liver;
}

void test_create_and_delete_list() {
    printf("Testing create_list and delete_list...\n");
    
    LinkedList list = create_list();
    assert(list.head == NULL);
    assert(list.tail == NULL);
    assert(list.size == 0);
    
    // Добавляем элементы и проверяем удаление
    Liver* liver1 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    StatusCode status = push_back_list(&list, liver1);
    assert(status == SUCCESS);
    assert(list.size == 1);
    
    delete_list(&list);
    assert(list.head == NULL);
    assert(list.tail == NULL);
    assert(list.size == 0);
    
    printf("create_list and delete_list tests passed!\n");
}

void test_push_and_pop_operations() {
    printf("Testing push and pop operations...\n");
    
    LinkedList list = create_list();
    
    // Test push_back
    Liver* liver1 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    StatusCode status1 = push_back_list(&list, liver1);
    assert(status1 == SUCCESS);
    assert(list.size == 1);
    assert(list.head->data == liver1);
    assert(list.tail->data == liver1);
    
    // Test push_front
    Liver* liver2 = create_test_liver(2, "Petrov", "Petr", "Petrovich", 20, 8, 1975, 'M', 60000.0);
    StatusCode status2 = push_front_list(&list, liver2);
    assert(status2 == SUCCESS);
    assert(list.size == 2);
    assert(list.head->data == liver2);
    assert(list.tail->data == liver1);
    
    // Test pop_front
    Liver* popped_front = pop_front_list(&list);
    assert(popped_front == liver2);
    assert(list.size == 1);
    assert(list.head->data == liver1);
    free(liver2);
    
    // Test pop_back
    Liver* popped_back = pop_back_list(&list);
    assert(popped_back == liver1);
    assert(list.size == 0);
    assert(list.head == NULL);
    assert(list.tail == NULL);
    free(liver1);
    
    delete_list(&list);
    printf("push and pop operations tests passed!\n");
}

void test_insert_and_delete_at() {
    printf("Testing insert_at and delete_at...\n");
    
    LinkedList list = create_list();
    
    Liver* liver1 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    Liver* liver2 = create_test_liver(2, "Petrov", "Petr", "Petrovich", 20, 8, 1975, 'M', 60000.0);
    Liver* liver3 = create_test_liver(3, "Sidorova", "Maria", "Ivanovna", 10, 3, 1985, 'W', 55000.0);
    
    StatusCode status1 = push_back_list(&list, liver1);
    StatusCode status2 = push_back_list(&list, liver3);
    assert(status1 == SUCCESS);
    assert(status2 == SUCCESS);
    
    // Insert at middle
    StatusCode status3 = insert_at_list(&list, 1, liver2);
    assert(status3 == SUCCESS);
    assert(list.size == 3);
    assert(get_at_list(&list, 1) == liver2);
    
    // Delete from middle - liver2 будет освобожден внутри delete_at_list
    StatusCode status4 = delete_at_list(&list, 1);
    assert(status4 == SUCCESS);
    assert(list.size == 2);
    assert(get_at_list(&list, 0) == liver1);
    assert(get_at_list(&list, 1) == liver3);
    
    // Delete from beginning - liver1 будет освобожден внутри delete_at_list
    StatusCode status5 = delete_at_list(&list, 0);
    assert(status5 == SUCCESS);
    assert(list.size == 1);
    assert(get_at_list(&list, 0) == liver3);
    
    // Delete from end - liver3 будет освобожден внутри delete_at_list
    StatusCode status6 = delete_at_list(&list, 0);
    assert(status6 == SUCCESS);
    assert(list.size == 0);
    
    // НЕ освобождаем liver1, liver2, liver3 здесь, потому что они уже были освобождены в delete_at_list
    // free(liver1);  // Уже освобождено в delete_at_list
    // free(liver2);  // Уже освобождено в delete_at_list  
    // free(liver3);  // Уже освобождено в delete_at_list
    
    delete_list(&list);
    printf("insert_at and delete_at tests passed!\n");
}

void test_stack_operations() {
    printf("Testing stack operations...\n");
    
    LinkedList stack = create_list();
    
    Liver* liver1 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    Liver* liver2 = create_test_liver(2, "Petrov", "Petr", "Petrovich", 20, 8, 1975, 'M', 60000.0);
    
    // Test push_stack
    push_stack(&stack, liver1);
    push_stack(&stack, liver2);
    assert(stack.size == 2);
    
    // Test peek_stack
    Liver* peeked = peek_stack(&stack);
    assert(peeked == liver2);
    
    // Test pop_stack
    Liver* popped = pop_stack(&stack);
    assert(popped == liver2);
    assert(stack.size == 1);
    
    free(liver2);
    delete_list(&stack);
    printf("stack operations tests passed!\n");
}

void test_queue_operations() {
    printf("Testing queue operations...\n");
    
    LinkedList queue = create_list();
    
    Liver* liver1 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    Liver* liver2 = create_test_liver(2, "Petrov", "Petr", "Petrovich", 20, 8, 1975, 'M', 60000.0);
    
    // Test enqueue
    enqueue(&queue, liver1);
    enqueue(&queue, liver2);
    assert(queue.size == 2);
    
    // Test peek_queue
    Liver* peeked = peek_queue(&queue);
    assert(peeked == liver1);
    
    // Test dequeue
    Liver* dequeued = dequeue(&queue);
    assert(dequeued == liver1);
    assert(queue.size == 1);
    
    free(liver1);
    delete_list(&queue);
    printf("queue operations tests passed!\n");
}

void test_is_equal_list() {
    printf("Testing is_equal_list...\n");
    
    LinkedList list1 = create_list();
    LinkedList list2 = create_list();
    
    // Empty lists should be equal
    assert(is_equal_list(&list1, &list2) == 1);
    
    // Add same data to both lists
    Liver* liver1 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    Liver* liver2 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    
    StatusCode status1 = push_back_list(&list1, liver1);
    StatusCode status2 = push_back_list(&list2, liver2);
    assert(status1 == SUCCESS);
    assert(status2 == SUCCESS);
    assert(is_equal_list(&list1, &list2) == 1);
    
    // Modify one list
    list2.head->data->income = 60000.0;
    assert(is_equal_list(&list1, &list2) == 0);
    
    delete_list(&list1);
    delete_list(&list2);
    printf("is_equal_list tests passed!\n");
}

void test_copy_liver() {
    printf("Testing copy_liver...\n");
    
    Liver* original = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    Liver* copy = copy_liver(original);
    
    assert(copy != NULL);
    assert(copy != original);
    assert(copy->id == original->id);
    assert(strcmp(copy->surname, original->surname) == 0);
    assert(strcmp(copy->name, original->name) == 0);
    assert(strcmp(copy->patronymic, original->patronymic) == 0);
    assert(copy->birth_date.day == original->birth_date.day);
    assert(copy->birth_date.month == original->birth_date.month);
    assert(copy->birth_date.year == original->birth_date.year);
    assert(copy->gender == original->gender);
    assert(copy->income == original->income);
    
    free(original);
    free(copy);
    printf("copy_liver tests passed!\n");
}

void test_is_latin_string() {
    printf("Testing is_latin_string...\n");
    
    assert(is_latin_string("Ivanov") == 1);
    assert(is_latin_string("Maria") == 1);
    assert(is_latin_string("") == 1);
    assert(is_latin_string("Ivanov123") == 0);
    assert(is_latin_string("Ivanov!") == 0);
    assert(is_latin_string("Иванов") == 0); // Cyrillic
    assert(is_latin_string(NULL) == 0);
    
    printf("is_latin_string tests passed!\n");
}

void test_calculate_age_in_days() {
    printf("Testing calculate_age_in_days...\n");
    
    Date date = {15, 5, 1980};
    long age = calculate_age_in_days(&date);
    
    assert(age > 0); // Should be positive number of days
    assert(age != -1); // Should not return error
    
    // Test with NULL
    assert(calculate_age_in_days(NULL) == -1);
    
    printf("calculate_age_in_days tests passed!\n");
}

void test_insert_sorted_by_age() {
    printf("Testing insert_sorted_by_age...\n");
    
    LinkedList list = create_list();
    
    // Younger person (born later)
    Liver* younger = create_test_liver(1, "Young", "Person", "Test", 1, 1, 2000, 'M', 30000.0);
    // Older person (born earlier)
    Liver* older = create_test_liver(2, "Old", "Person", "Test", 1, 1, 1970, 'M', 70000.0);
    
    // Insert younger first
    insert_sorted_by_age(&list, younger);
    assert(list.size == 1);
    assert(list.head->data == younger);
    
    // Insert older - should come before younger
    insert_sorted_by_age(&list, older);
    assert(list.size == 2);
    assert(list.head->data == older); // Older should be first
    assert(list.tail->data == younger); // Younger should be last
    
    delete_list(&list);
    printf("insert_sorted_by_age tests passed!\n");
}

void test_file_operations() {
    printf("Testing file operations...\n");
    
    LinkedList list = create_list();
    
    // Create test data
    Liver* liver1 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    Liver* liver2 = create_test_liver(2, "Petrova", "Anna", "Sergeevna", 20, 8, 1990, 'W', 55000.0);
    
    StatusCode status1 = push_back_list(&list, liver1);
    StatusCode status2 = push_back_list(&list, liver2);
    assert(status1 == SUCCESS);
    assert(status2 == SUCCESS);
    
    // Test write to file
    const char* test_filename = "test_residents.txt";
    StatusCode write_status = write_to_file(&list, test_filename);
    assert(write_status == SUCCESS);
    
    // Test read from file
    LinkedList loaded_list = create_list();
    StatusCode read_status = read_from_file(&loaded_list, test_filename);
    assert(read_status == SUCCESS);
    assert(loaded_list.size == 2);
    
    // Clean up
    remove(test_filename);
    delete_list(&list);
    delete_list(&loaded_list);
    
    printf("file operations tests passed!\n");
}

void test_undo_operations() {
    printf("Testing undo operations...\n");
    
    // Test 1: ADD operation and undo
    printf("  Testing ADD operation undo...\n");
    LinkedList list1 = create_list();
    undo_top = -1;
    total_modifications = 0;
    
    Liver* liver1 = create_test_liver(1, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    
    StatusCode status = push_back_list(&list1, liver1);
    assert(status == SUCCESS);
    assert(list1.size == 1);
    
    push_undo_operation(OP_ADD, copy_liver(liver1), NULL, NULL, 0);
    assert(undo_top == 0);
    assert(total_modifications == 1);
    
    UndoOperation op = undo_stack[0];
    int undo_result = undo_single_operation(&list1, op);
    assert(undo_result == 1);
    assert(list1.size == 0);
    
    delete_list(&list1);
    
    // Test 2: Multiple operations undo
    printf("  Testing multiple operations undo...\n");
    LinkedList list2 = create_list();
    undo_top = -1;
    total_modifications = 0;
    
    // Добавим две операции
    Liver* liver2_1 = create_test_liver(2, "Ivanov", "Ivan", "Ivanovich", 15, 5, 1980, 'M', 50000.0);
    status = push_back_list(&list2, liver2_1);
    assert(status == SUCCESS);
    push_undo_operation(OP_ADD, copy_liver(liver2_1), NULL, NULL, 0);
    
    Liver* liver2_2 = create_test_liver(3, "Petrov", "Petr", "Petrovich", 20, 8, 1975, 'M', 60000.0);
    status = push_back_list(&list2, liver2_2);
    assert(status == SUCCESS);
    push_undo_operation(OP_ADD, copy_liver(liver2_2), NULL, NULL, 1);
    
    assert(undo_top == 1);
    assert(total_modifications == 2);
    assert(list2.size == 2);
    
    printf("    Before undo: list size = %zu, undo_top = %d\n", list2.size, undo_top);
    
    // Отменяем все операции
    undo_last_operations(&list2);
    
    printf("    After undo: list size = %zu, undo_top = %d\n", list2.size, undo_top);
    
    // Проверяем, что все операции отменились
    assert(total_modifications == 0);
    assert(list2.size == 0); // Оба жителя должны быть удалены
    
    delete_list(&list2);
    
    printf("All undo operations tests passed!\n");
}

void test_edge_cases() {
    printf("Testing edge cases...\n");
    
    LinkedList list = create_list();
    
    // Test with NULL parameters
    StatusCode status1 = push_back_list(NULL, NULL);
    assert(status1 == ERROR_NULL_POINTER);
    
    StatusCode status2 = push_front_list(NULL, NULL);
    assert(status2 == ERROR_NULL_POINTER);
    
    StatusCode status3 = insert_at_list(NULL, 0, NULL);
    assert(status3 == ERROR_NULL_POINTER);
    
    StatusCode status4 = delete_at_list(NULL, 0);
    assert(status4 == ERROR_NULL_POINTER);
    
    pop_back_list(NULL);
    pop_front_list(NULL);
    get_at_list(NULL, 0);
    
    // Test empty list operations
    assert(pop_back_list(&list) == NULL);
    assert(pop_front_list(&list) == NULL);
    assert(peek_stack(&list) == NULL);
    assert(peek_queue(&list) == NULL);
    
    // Test out of bounds
    Liver* liver = create_test_liver(1, "Test", "Test", "Test", 1, 1, 2000, 'M', 10000.0);
    StatusCode status5 = insert_at_list(&list, 100, liver); // Should not crash
    assert(status5 == ERROR_INVALID_PARAMETER);
    
    StatusCode status6 = delete_at_list(&list, 100); // Should not crash
    assert(status6 == ERROR_INVALID_PARAMETER);
    
    assert(get_at_list(&list, 100) == NULL);
    
    free(liver);
    delete_list(&list);
    printf("edge cases tests passed!\n");
}

void test_comprehensive_scenario() {
    printf("Testing comprehensive scenario...\n");
    
    LinkedList list = create_list();
    
    // Add multiple residents
    Liver* liver1 = create_test_liver(1, "Smith", "John", "Michael", 10, 1, 1985, 'M', 75000.0);
    Liver* liver2 = create_test_liver(2, "Johnson", "Sarah", "Marie", 15, 3, 1990, 'W', 65000.0);
    Liver* liver3 = create_test_liver(3, "Williams", "Robert", "James", 20, 6, 1975, 'M', 85000.0);
    
    insert_sorted_by_age(&list, liver1);
    insert_sorted_by_age(&list, liver2);
    insert_sorted_by_age(&list, liver3);
    
    assert(list.size == 3);
    
    // Test search functionality
    printf("Comprehensive scenario: Testing search...\n");
    // Note: This will require manual input or mocking
    
    // Test modification
    printf("Comprehensive scenario: Testing modification...\n");
    // Note: This will require manual input or mocking
    
    delete_list(&list);
    printf("comprehensive scenario tests completed!\n");
}

int main() {
    printf("Running residents management system tests...\n\n");
    
    test_create_and_delete_list();
    test_push_and_pop_operations();
    test_insert_and_delete_at();
    test_stack_operations();
    test_queue_operations();
    test_is_equal_list();
    test_copy_liver();
    test_is_latin_string();
    test_calculate_age_in_days();
    test_insert_sorted_by_age();
    test_file_operations();
    test_undo_operations();
    test_edge_cases();
    test_comprehensive_scenario();
    
    printf("\nAll residents management system tests completed successfully!\n");
    return 0;
}