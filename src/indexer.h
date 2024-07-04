"#pragma once
#include <stdio.h>
typedef struct FileInfo { char path[256]; long size; struct FileInfo* next; } FileInfo;
void index_directory(const char* dir, FileInfo** out);
void print_index(FileInfo* list);
void free_index(FileInfo* list);
"