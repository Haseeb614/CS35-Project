#ifndef LOADER_H
#define LOADER_H

#include "list.h"

// Reads a records CSV file (id,title,year,citations) and populates list.
// Skips the header line. Rejects duplicate IDs (calls isDuplicate, prints warning).
// Returns the number of records successfully loaded, or -1 on file-open error.
int loadRecords(const char* filePath, PaperList* list);

#endif // LOADER_H
