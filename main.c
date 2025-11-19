#include "funcs.h"

void display_menu(void) {
    printf("1. Show all residents\n");
    printf("2. Add a resident\n");
    printf("3. Remove resident\n");
    printf("4. Change resident details\n");
    printf("5. Search for residents\n");
    printf("6. Load from another file\n");
    printf("7. Save to file\n");
    printf("8. Undo recent operations\n");
    printf("0. Exit\n");
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        return 1;
    }
    
    const char* input_filename = argv[1];
    LinkedList residents = create_list();
    int choice;
    char filename[100];
    
    StatusCode load_status = read_from_file(&residents, input_filename);
    if (load_status == SUCCESS) {
        printf("Data successfully loaded from file '%s'. %zu residents loaded.\n", 
               input_filename, residents.size);
    } else {
        printf("Error: Failed to load data from file '%s' (error code: %d)\n", input_filename, load_status);
        return 1;
    }
    
    do {
        display_menu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Input error.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();
        
        switch (choice) {
            case 1:
                printf("\nList of all residents\n");
                if (residents.size == 0) {
                    printf("The list of residents is empty.\n");
                } else {
                    display_residents(&residents);
                }
                break;
                
            case 2:
                printf("\nAdding a new resident\n");
                add_resident(&residents);
                printf("Resident added.\n");
                break;
                
            case 3:
                printf("\nRemoving a resident\n");
                if (residents.size == 0) {
                    printf("The list of residents is empty.\n");
                } else {
                    delete_resident(&residents);
                    printf("The resident has been removed.\n");
                }
                break;
                
            case 4:
                printf("\nChanging resident details\n");
                if (residents.size == 0) {
                    printf("The list of residents is empty.\n");
                } else {
                    modify_resident(&residents);
                    printf("Resident's details have been changed.\n");
                }
                break;
                
            case 5:
                printf("\nSearch for residents\n");
                if (residents.size == 0) {
                    printf("The list of residents is empty.\n");
                } else {
                    search_residents(&residents);
                }
                break;
                
            case 6:
                printf("\nLoading from another file\n");
                printf("Enter file name: ");
                if (fgets(filename, sizeof(filename), stdin) != NULL) {
                    filename[strcspn(filename, "\n")] = '\0';
                    
                    LinkedList temp_list = create_list();
                    StatusCode read_status = read_from_file(&temp_list, filename);
                    if (read_status == SUCCESS) {
                        delete_list(&residents);
                        residents = temp_list;
                        printf("Data saved to file '%s'. Saved %zu residents.\n", filename, residents.size);
                    } else {
                        printf("Error saving data to file '%s' (error code: %d).\n", filename, read_status);
                        delete_list(&temp_list);
                    }
                }
                break;
                
            case 7:
                printf("\nSaving to file\n");
                if (residents.size == 0) {
                    printf("The list of residents is empty.\n");
                } else {
                    printf("Enter file name (default '%s'): ", input_filename);
                    if (fgets(filename, sizeof(filename), stdin) != NULL) {
                        filename[strcspn(filename, "\n")] = '\0';
                        if (strlen(filename) == 0) {
                            strcpy(filename, input_filename);
                        }
                        
                        StatusCode write_status = write_to_file(&residents, filename);
                        if (write_status == SUCCESS) {
                            printf("Data saved to file '%s'. Saved %zu residents.\n", filename, residents.size);
                        } else {
                            printf("Error saving data to file '%s' (error code: %d).\n", filename, write_status);
                        }
                    }
                }
                break;
                
            case 8:
                printf("\nCanceling operations\n");
                if (total_modifications == 0) {
                    printf("There are no operations to undo.\n");
                } else {
                    undo_last_operations(&residents);
                    printf("The last operations were cancelled.\n");
                }
                break;
                
            case 0:
                if (residents.size > 0) {
                    printf("Saving data to file '%s'\n", input_filename);
                    StatusCode save_status = write_to_file(&residents, input_filename);
                    if (save_status == SUCCESS) {
                        printf("Data saved to file '%s'.\n", input_filename);
                    } else {
                        printf("Error saving data to file '%s' (error code: %d).\n", input_filename, save_status);
                    }
                }
                break;
                
            default:
                printf("Select an action from 0 to 8.\n");
                break;
        }
        
        if (choice != 0) {
            printf("\nPress Enter to continue");
            getchar();
        }
        
    } while (choice != 0);
    
    delete_list(&residents);
    return 0;
}