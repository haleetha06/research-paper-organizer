#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "database.h"

// Function Prototypes
int saveToFile(PaperDB* db, const char* filename);
PaperDB* loadFromFile(const char* filename);

#endif