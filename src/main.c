"#include <stdio.h>
#include "indexer.h"

int main(int argc, char** argv) {
    const char* dir = argc > 1 ? argv[1] : ".";
    FileInfo* list = NULL;
    index_directory(dir, &list);
    print_index(list);
    free_index(list);
    return 0;
}
"