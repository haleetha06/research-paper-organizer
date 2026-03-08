#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "database.h"
#include "file_handler.h"
#include "sample_data.h"

#define MAX_DISPLAY_WIDTH 80
#define MAX_DELETE_IDS 50
#define DISPLAY_LINE "================================================================================"
#define ADMIN_USERNAME "halitha"
#define ADMIN_PASSWORD "24157"

// Function Prototypes
int getCurrentYear(void);
int isValidYear(int year);
void printCentered(const char* text, int width);
void printSectionHeader(const char* title);
void printSubHeader(const char* title);
void displayPaperDetailed(Paper* paper, int index);
void displaySearchResults(Paper** results, int count, const char* searchType, const char* query);
void displayAllPapers(PaperDB* db);
int authenticateAdmin(void);
int parsePaperNumbers(const char* input, int* numbers, int max_count);
void deletePaper(PaperDB* db);
void displayMainMenu(void);

// Get current year
int getCurrentYear(void) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    return tm.tm_year + 1900;
}

// Validate year input
int isValidYear(int year) {
    int current_year = getCurrentYear();
    return (year >= 1900 && year <= current_year);
}

// Print centered text
void printCentered(const char* text, int width) {
    int padding = (width - (int)strlen(text)) / 2;
    if (padding < 0) padding = 0;
    printf("%*s%s%*s\n", padding, "", text, padding, "");
}

// Print section header
void printSectionHeader(const char* title) {
    printf("\n%s\n", DISPLAY_LINE);
    printCentered(title, MAX_DISPLAY_WIDTH);
    printf("%s\n", DISPLAY_LINE);
}

// Print sub header
void printSubHeader(const char* title) {
    printf("\n%s\n", title);
    for (size_t i = 0; i < strlen(title); i++) printf("-");
    printf("\n");
}

// Display paper details
void displayPaperDetailed(Paper* paper, int index) {
    if (index > 0) {
        printf("\n%s\n", DISPLAY_LINE);
    }
    
    if (index >= 0) {
        printf("[Paper #%d]\n", index + 1);
    }
    
    printf("Title:    %s\n", paper->title);
    
    printf("Authors:  ");
    for (int i = 0; i < paper->author_count; i++) {
        printf("%s", paper->authors[i]);
        if (i < paper->author_count - 1) printf(", ");
    }
    printf("\n");
    
    printf("Year:     %d\n", paper->year);
    
    printf("Keywords: ");
    for (int i = 0; i < paper->keyword_count; i++) {
        printf("%s", paper->keywords[i]);
        if (i < paper->keyword_count - 1) printf(", ");
    }
    printf("\n");
}

// Display search results
void displaySearchResults(Paper** results, int count, const char* searchType, const char* query) {
    if (count == 0) {
        printf("\nNo papers found with %s: '%s'\n", searchType, query);
        return;
    }
    
    printSectionHeader("SEARCH RESULTS");
    printf("Found %d paper(s) with %s: '%s'\n", count, searchType, query);
    
    for (int i = 0; i < count; i++) {
        displayPaperDetailed(results[i], i);
    }
    
    printf("\n%s\n", DISPLAY_LINE);
}

// Display all papers
void displayAllPapers(PaperDB* db) {
    if (db->count == 0) {
        printf("\nNo papers in the database.\n");
        return;
    }
    
    printSectionHeader("ALL RESEARCH PAPERS");
    printf("Total papers in database: %d\n", db->count);
    
    for (int i = 0; i < db->count; i++) {
        displayPaperDetailed(db->papers[i], i);
    }
    
    printf("\n%s\n", DISPLAY_LINE);
}

// Admin authentication
int authenticateAdmin(void) {
    char username[50];
    char password[50];
    
    printf("\n=== ADMIN AUTHENTICATION REQUIRED ===\n");
    printf("Username: ");
    if (fgets(username, sizeof(username), stdin) == NULL) {
        return 0;
    }
    username[strcspn(username, "\n")] = '\0';
    
    printf("Password: ");
    if (fgets(password, sizeof(password), stdin) == NULL) {
        return 0;
    }
    password[strcspn(password, "\n")] = '\0';
    
    if (strcmp(username, ADMIN_USERNAME) == 0 && strcmp(password, ADMIN_PASSWORD) == 0) {
        printf("Authentication successful! Admin access granted.\n");
        return 1;
    } else {
        printf("Authentication failed! Invalid username or password.\n");
        return 0;
    }
}

// Parse comma-separated numbers
int parsePaperNumbers(const char* input, int* numbers, int max_count) {
    char buffer[200];
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    
    int count = 0;
    char* token = strtok(buffer, ",");
    
    while (token != NULL && count < max_count) {
        char cleaned_token[20];
        int j = 0;
        for (size_t i = 0; token[i] != '\0'; i++) {
            if (!isspace((unsigned char)token[i])) {
                cleaned_token[j++] = token[i];
            }
        }
        cleaned_token[j] = '\0';
        
        if (strlen(cleaned_token) > 0) {
            numbers[count++] = atoi(cleaned_token);
        }
        
        token = strtok(NULL, ",");
    }
    
    return count;
}

// Delete paper functionality
void deletePaper(PaperDB* db) {
    if (db->count == 0) {
        printf("\nNo papers in the database to delete.\n");
        return;
    }
    
    if (!authenticateAdmin()) {
        printf("Access denied. Paper deletion requires admin privileges.\n");
        return;
    }
    
    printSectionHeader("DELETE RESEARCH PAPER");
    displayAllPapers(db);
    
    printf("\nEnter paper number(s) to delete (comma-separated, e.g., 1,3,5): ");
    
    char input[200];
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error reading input.\n");
        return;
    }
    input[strcspn(input, "\n")] = '\0';
    
    int paperNumbers[MAX_DELETE_IDS];
    int numToDelete = parsePaperNumbers(input, paperNumbers, MAX_DELETE_IDS);
    
    if (numToDelete == 0) {
        printf("No valid paper numbers entered.\n");
        return;
    }
    
    printf("\nPapers to be deleted:\n");
    int validPapers[MAX_DELETE_IDS];
    int validCount = 0;
    
    for (int i = 0; i < numToDelete; i++) {
        int paperIndex = paperNumbers[i];
        if (paperIndex >= 1 && paperIndex <= db->count) {
            validPapers[validCount++] = paperIndex - 1;
            printf("\nPaper #%d:\n", paperIndex);
            displayPaperDetailed(db->papers[paperIndex - 1], -1);
        } else {
            printf("Invalid paper number: %d (must be between 1 and %d)\n", paperIndex, db->count);
        }
    }
    
    if (validCount == 0) {
        printf("No valid papers to delete.\n");
        return;
    }
    
    char confirm;
    printf("\nAre you sure you want to delete %d paper(s)? (y/n): ", validCount);
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error reading confirmation.\n");
        return;
    }
    confirm = input[0];
    
    if (confirm == 'y' || confirm == 'Y') {
        for (int i = 0; i < validCount - 1; i++) {
            for (int j = i + 1; j < validCount; j++) {
                if (validPapers[i] < validPapers[j]) {
                    int temp = validPapers[i];
                    validPapers[i] = validPapers[j];
                    validPapers[j] = temp;
                }
            }
        }
        
        int successCount = 0;
        for (int i = 0; i < validCount; i++) {
            if (removePaperFromDB(db, validPapers[i])) {
                successCount++;
            }
        }
        
        printf("Successfully deleted %d out of %d paper(s).\n", successCount, validCount);
    } else {
        printf("Deletion cancelled.\n");
    }
}

// Display main menu
void displayMainMenu(void) {
    printSectionHeader("ACADEMIC RESEARCH PAPER ORGANIZER");
    printf("1. Insert Research Paper\n");
    printf("2. Search Papers by Title Prefix\n");
    printf("3. Search Papers by Author Prefix\n");
    printf("4. Search Papers by Keyword Prefix\n");
    printf("5. Search Papers by Year\n");
    printf("6. Display All Papers\n");
    printf("7. Delete Research Paper (Admin Only)\n");
    printf("8. Save Database\n");
    printf("9. Exit Without Saving\n");
    printf("10. Save and Exit\n");
    printf("%s\n", DISPLAY_LINE);
    printf("Enter your choice: ");
}

// Main function
int main(void) {
    PaperDB* db = createPaperDB();
    if (!db) {
        printf("Failed to initialize database!\n");
        return 1;
    }
    
    int choice;
    char buffer[100];
    int current_year = getCurrentYear();
    
    PaperDB* loaded_db = loadFromFile("papers.dat");
    if (loaded_db) {
        freePaperDB(db);
        db = loaded_db;
        printf("\nLoaded %d papers from file.\n", db->count);
    } else {
        addSamplePapers(db);
        printf("\nInitialized with sample research papers.\n");
    }
    
    while (1) {
        displayMainMenu();
        
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;
        if (sscanf(buffer, "%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        
        if (choice == 1) {
            printSectionHeader("INSERT NEW RESEARCH PAPER");
            
            char title[MAX_TITLE_LENGTH];
            char authors[MAX_AUTHORS][MAX_AUTHOR_LENGTH];
            int author_count = 0;
            int year;
            char keywords[MAX_KEYWORDS][MAX_KEYWORD_LENGTH];
            int keyword_count = 0;
            
            printf("Enter Title: ");
            if (fgets(title, sizeof(title), stdin) == NULL) {
                printf("Error reading title.\n");
                continue;
            }
            title[strcspn(title, "\n")] = '\0';
            
            if (strlen(title) == 0) {
                printf("Title cannot be empty.\n");
                continue;
            }
            
            printf("Enter Author Count (max %d): ", MAX_AUTHORS);
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                printf("Error reading author count.\n");
                continue;
            }
            if (sscanf(buffer, "%d", &author_count) != 1 || author_count <= 0 || author_count > MAX_AUTHORS) {
                printf("Invalid author count. Please enter a number between 1 and %d.\n", MAX_AUTHORS);
                continue;
            }
            
            for (int i = 0; i < author_count; i++) {
                printf("Enter Author %d: ", i + 1);
                if (fgets(authors[i], sizeof(authors[i]), stdin) == NULL) {
                    printf("Error reading author.\n");
                    continue;
                }
                authors[i][strcspn(authors[i], "\n")] = '\0';
                
                if (strlen(authors[i]) == 0) {
                    printf("Author name cannot be empty.\n");
                    i--;
                    continue;
                }
            }
            
            printf("Enter Year (1900-%d): ", current_year);
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                printf("Error reading year.\n");
                continue;
            }
            if (sscanf(buffer, "%d", &year) != 1 || !isValidYear(year)) {
                printf("Invalid year. Please enter a year between 1900 and %d.\n", current_year);
                continue;
            }
            
            printf("Enter Keyword Count (max %d): ", MAX_KEYWORDS);
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                printf("Error reading keyword count.\n");
                continue;
            }
            if (sscanf(buffer, "%d", &keyword_count) != 1 || keyword_count <= 0 || keyword_count > MAX_KEYWORDS) {
                printf("Invalid keyword count. Please enter a number between 1 and %d.\n", MAX_KEYWORDS);
                continue;
            }
            
            for (int i = 0; i < keyword_count; i++) {
                printf("Enter Keyword %d: ", i + 1);
                if (fgets(keywords[i], sizeof(keywords[i]), stdin) == NULL) {
                    printf("Error reading keyword.\n");
                    continue;
                }
                keywords[i][strcspn(keywords[i], "\n")] = '\0';
                
                if (strlen(keywords[i]) == 0) {
                    printf("Keyword cannot be empty.\n");
                    i--;
                    continue;
                }
            }
            
            Paper* paper = createPaper(title, authors, author_count, year, keywords, keyword_count);
            if (paper && addPaperToDB(db, paper)) {
                printf("\nPaper inserted successfully!\n");
            } else {
                printf("\nFailed to insert paper!\n");
                if (paper) free(paper);
            }
            
        } else if (choice == 2) {
            printSectionHeader("SEARCH BY TITLE PREFIX");
            
            char prefix[100];
            printf("Enter title prefix to search: ");
            if (fgets(prefix, sizeof(prefix), stdin) == NULL) {
                printf("Error reading search term.\n");
                continue;
            }
            prefix[strcspn(prefix, "\n")] = '\0';
            
            int count;
            Paper** results = searchByTitle(db, prefix, &count);
            displaySearchResults(results, count, "title prefix", prefix);
            
        } else if (choice == 3) {
            printSectionHeader("SEARCH BY AUTHOR PREFIX");
            
            char prefix[100];
            printf("Enter author prefix to search: ");
            if (fgets(prefix, sizeof(prefix), stdin) == NULL) {
                printf("Error reading search term.\n");
                continue;
            }
            prefix[strcspn(prefix, "\n")] = '\0';
            
            int count;
            Paper** results = searchByAuthor(db, prefix, &count);
            displaySearchResults(results, count, "author prefix", prefix);
            
        } else if (choice == 4) {
            printSectionHeader("SEARCH BY KEYWORD PREFIX");
            
            char prefix[100];
            printf("Enter keyword prefix to search: ");
            if (fgets(prefix, sizeof(prefix), stdin) == NULL) {
                printf("Error reading search term.\n");
                continue;
            }
            prefix[strcspn(prefix, "\n")] = '\0';
            
            int count;
            Paper** results = searchByKeyword(db, prefix, &count);
            displaySearchResults(results, count, "keyword prefix", prefix);
            
        } else if (choice == 5) {
            printSectionHeader("SEARCH BY YEAR");
            
            int year;
            printf("Enter year to search (1900-%d): ", current_year);
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                printf("Error reading year.\n");
                continue;
            }
            if (sscanf(buffer, "%d", &year) != 1 || !isValidYear(year)) {
                printf("Invalid year. Please enter a year between 1900 and %d.\n", current_year);
                continue;
            }
            
            int count;
            Paper** results = searchByYear(db, year, &count);
            char yearStr[10];
            sprintf(yearStr, "%d", year);
            displaySearchResults(results, count, "year", yearStr);
            
            free(results);
            
        } else if (choice == 6) {
            displayAllPapers(db);
            
        } else if (choice == 7) {
            deletePaper(db);
            
        } else if (choice == 8) {
            if (saveToFile(db, "papers.dat")) {
                printf("\nDatabase saved successfully to 'papers.dat'!\n");
            } else {
                printf("\nFailed to save database!\n");
            }
            
        } else if (choice == 9) {
            char confirm;
            printf("\nAre you sure you want to exit without saving? (y/n): ");
            if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
                confirm = buffer[0];
                if (confirm == 'y' || confirm == 'Y') {
                    printf("Exiting without saving...\n");
                    break;
                } else {
                    printf("Continuing...\n");
                }
            }
            
        } else if (choice == 10) {
            if (saveToFile(db, "papers.dat")) {
                printf("Database saved successfully to 'papers.dat'!\n");
            } else {
                printf("Failed to save database!\n");
            }
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid choice! Please enter a number between 1 and 10.\n");
        }
        
        if (choice != 9 && choice != 10) {
            printf("\nPress Enter to continue...");
            getchar();
        }
    }
    
    freePaperDB(db);
    return 0;
}