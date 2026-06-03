#include "suffix_tree.h"

#include <stdio.h>

static void print_usage(const char *program_name) {
    printf("Usage: %s <text> [pattern ...]\n", program_name);
    printf("Example: %s banana ana nan apple\n", program_name);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    SuffixTree *tree = suffix_tree_build(argv[1]);
    if (tree == NULL) {
        fprintf(stderr, "failed to build suffix tree\n");
        return 1;
    }

    printf("Suffix tree for: %s\n", argv[1]);
    suffix_tree_print(tree);

    for (int i = 2; i < argc; ++i) {
        printf("contains(\"%s\") = %s\n", argv[i], suffix_tree_contains(tree, argv[i]) ? "true" : "false");
    }

    suffix_tree_free(tree);
    return 0;
}