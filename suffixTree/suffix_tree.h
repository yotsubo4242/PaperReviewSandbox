#ifndef SUFFIX_TREE_H
#define SUFFIX_TREE_H

#include <stdbool.h>

typedef struct SuffixTree SuffixTree;

SuffixTree *suffix_tree_build(const char *text);
bool suffix_tree_contains(const SuffixTree *tree, const char *pattern);
void suffix_tree_print(const SuffixTree *tree);
void suffix_tree_free(SuffixTree *tree);

#endif