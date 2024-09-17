"#include <stdio.h>
#include "../src/indexer.h"

int main() {
    FileInfo* list = NULL;
    index_directory(".", &list);
    int count = 0;
    for (FileInfo* p = list; p; p = p->next) count++;
    free_index(list);
    if (count < 1) { printf("FAIL\n"); return 1; }
    printf("PASS files=%d\n", count); return 0;
}
"