"#include "indexer.h"
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

static void add_file(FileInfo** list, const char* path, long size) {
    FileInfo* fi = malloc(sizeof(FileInfo));
    strncpy(fi->path, path, 255);
    fi->size = size;
    fi->next = *list;
    *list = fi;
}

void index_directory(const char* dir, FileInfo** out) {
    DIR* d = opendir(dir);
    if (!d) return;
    struct dirent* entry;
    while ((entry = readdir(d)) != NULL) {
        if (entry->d_name[0] == ".") continue;
        char path[512];
        snprintf(path, sizeof(path), "%s/%s", dir, entry->d_name);
        struct stat st;
        if (stat(path, &st) == 0 && S_ISREG(st.st_mode)) {
            add_file(out, path, st.st_size);
        }
    }
    closedir(d);
}

void print_index(FileInfo* list) {
    while (list) { printf("%8ld %s\n", list->size, list->path); list = list->next; }
}

void free_index(FileInfo* list) {
    while (list) { FileInfo* tmp = list; list = list->next; free(tmp); }
}
"