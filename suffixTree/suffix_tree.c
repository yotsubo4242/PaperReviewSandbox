#include "suffix_tree.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct STNode {
    int start;
    int *end;
    struct STNode *suffix_link;
    struct STNode *children[256];
    int suffix_index;
} STNode;

struct SuffixTree {
    char *text;
    int size;
    STNode *root;
    STNode *active_node;
    STNode *last_new_node;
    int active_edge;
    int active_length;
    int remaining_suffix_count;
    int leaf_end;
    int *root_end;
};

static STNode *new_node(int start, int *end) {
    STNode *node = (STNode *)calloc(1, sizeof(STNode));
    if (node == NULL) {
        return NULL;
    }

    node->start = start;
    node->end = end;
    node->suffix_link = NULL;
    node->suffix_index = -1;
    return node;
}

static int edge_length(const STNode *node) {
    return *(node->end) - node->start + 1;
}

static bool walk_down(SuffixTree *tree, STNode *next) {
    int length = edge_length(next);
    if (tree->active_length < length) {
        return false;
    }

    tree->active_edge += length;
    tree->active_length -= length;
    tree->active_node = next;
    return true;
}

static unsigned char choose_sentinel(const char *text) {
    bool used[256] = {false};
    for (const unsigned char *p = (const unsigned char *)text; *p != '\0'; ++p) {
        used[*p] = true;
    }

    for (int candidate = 1; candidate < 256; ++candidate) {
        if (!used[candidate]) {
            return (unsigned char)candidate;
        }
    }

    return 0;
}

static void extend_suffix_tree(SuffixTree *tree, int pos) {
    tree->leaf_end = pos;
    tree->remaining_suffix_count++;
    tree->last_new_node = NULL;

    while (tree->remaining_suffix_count > 0) {
        if (tree->active_length == 0) {
            tree->active_edge = pos;
        }

        unsigned char current_char = (unsigned char)tree->text[tree->active_edge];
        STNode *next = tree->active_node->children[current_char];

        if (next == NULL) {
            tree->active_node->children[current_char] = new_node(pos, &tree->leaf_end);
            if (tree->active_node->children[current_char] == NULL) {
                return;
            }

            if (tree->last_new_node != NULL) {
                tree->last_new_node->suffix_link = tree->active_node;
                tree->last_new_node = NULL;
            }
        } else {
            if (walk_down(tree, next)) {
                continue;
            }

            unsigned char next_char = (unsigned char)tree->text[next->start + tree->active_length];
            if (next_char == (unsigned char)tree->text[pos]) {
                if (tree->last_new_node != NULL && tree->active_node != tree->root) {
                    tree->last_new_node->suffix_link = tree->active_node;
                    tree->last_new_node = NULL;
                }
                tree->active_length++;
                break;
            }

            int *split_end = (int *)malloc(sizeof(int));
            if (split_end == NULL) {
                return;
            }
            *split_end = next->start + tree->active_length - 1;

            STNode *split = new_node(next->start, split_end);
            if (split == NULL) {
                free(split_end);
                return;
            }

            tree->active_node->children[current_char] = split;
            split->children[(unsigned char)tree->text[pos]] = new_node(pos, &tree->leaf_end);
            if (split->children[(unsigned char)tree->text[pos]] == NULL) {
                return;
            }

            next->start += tree->active_length;
            split->children[(unsigned char)tree->text[next->start]] = next;

            if (tree->last_new_node != NULL) {
                tree->last_new_node->suffix_link = split;
            }
            tree->last_new_node = split;
        }

        tree->remaining_suffix_count--;

        if (tree->active_node == tree->root && tree->active_length > 0) {
            tree->active_length--;
            tree->active_edge = pos - tree->remaining_suffix_count + 1;
        } else if (tree->active_node != tree->root) {
            tree->active_node = tree->active_node->suffix_link != NULL ? tree->active_node->suffix_link : tree->root;
        }
    }
}

static void set_suffix_index_by_dfs(const SuffixTree *tree, STNode *node, int label_height) {
    if (node == NULL) {
        return;
    }

    bool is_leaf = true;
    for (int i = 0; i < 256; ++i) {
        if (node->children[i] != NULL) {
            is_leaf = false;
            set_suffix_index_by_dfs(tree, node->children[i], label_height + edge_length(node->children[i]));
        }
    }

    if (is_leaf) {
        node->suffix_index = tree->size - label_height;
    }
}

static void print_edge_label(const SuffixTree *tree, const STNode *node) {
    const int sentinel_index = tree->size - 1;
    for (int i = 0; i < edge_length(node); ++i) {
        int text_index = node->start + i;
        if (text_index == sentinel_index) {
            fputs("(end)", stdout);
        } else {
            putchar(tree->text[text_index]);
        }
    }
}

static void print_dfs(const SuffixTree *tree, const STNode *node, int depth) {
    if (node == NULL) {
        return;
    }

    for (int i = 0; i < 256; ++i) {
        const STNode *child = node->children[i];
        if (child == NULL) {
            continue;
        }

        printf("%*s", depth * 2, "");
        printf("[%d] ", child->suffix_index);
        print_edge_label(tree, child);
        putchar('\n');
        print_dfs(tree, child, depth + 1);
    }
}

static void free_node(STNode *node) {
    if (node == NULL) {
        return;
    }

    bool has_child = false;
    for (int i = 0; i < 256; ++i) {
        if (node->children[i] != NULL) {
            has_child = true;
        }
        free_node(node->children[i]);
    }

    if (has_child) {
        free(node->end);
    }
    free(node);
}

SuffixTree *suffix_tree_build(const char *text) {
    if (text == NULL) {
        return NULL;
    }

    size_t input_length = strlen(text);
    unsigned char sentinel = choose_sentinel(text);

    SuffixTree *tree = (SuffixTree *)calloc(1, sizeof(SuffixTree));
    if (tree == NULL) {
        return NULL;
    }

    tree->text = (char *)malloc(input_length + 2);
    if (tree->text == NULL) {
        free(tree);
        return NULL;
    }

    memcpy(tree->text, text, input_length);
    tree->text[input_length] = (char)sentinel;
    tree->text[input_length + 1] = '\0';
    tree->size = (int)input_length + 1;
    tree->root_end = (int *)malloc(sizeof(int));
    if (tree->root_end == NULL) {
        free(tree->text);
        free(tree);
        return NULL;
    }
    *tree->root_end = -1;

    tree->root = new_node(-1, tree->root_end);
    if (tree->root == NULL) {
        free(tree->root_end);
        free(tree->text);
        free(tree);
        return NULL;
    }
    tree->root->suffix_link = tree->root;

    tree->active_node = tree->root;
    tree->active_edge = -1;
    tree->active_length = 0;
    tree->remaining_suffix_count = 0;
    tree->leaf_end = -1;
    tree->last_new_node = NULL;

    for (int i = 0; i < tree->size; ++i) {
        extend_suffix_tree(tree, i);
    }

    set_suffix_index_by_dfs(tree, tree->root, 0);
    return tree;
}

bool suffix_tree_contains(const SuffixTree *tree, const char *pattern) {
    if (tree == NULL || pattern == NULL) {
        return false;
    }

    const STNode *node = tree->root;
    size_t pattern_index = 0;
    size_t pattern_length = strlen(pattern);

    while (pattern_index < pattern_length) {
        const unsigned char c = (unsigned char)pattern[pattern_index];
        const STNode *child = node->children[c];
        if (child == NULL) {
            return false;
        }

        int edge_len = edge_length(child);
        for (int i = 0; i < edge_len && pattern_index < pattern_length; ++i) {
            if ((unsigned char)tree->text[child->start + i] != (unsigned char)pattern[pattern_index]) {
                return false;
            }
            pattern_index++;
        }

        node = child;
    }

    return true;
}

void suffix_tree_print(const SuffixTree *tree) {
    if (tree == NULL) {
        return;
    }

    print_dfs(tree, tree->root, 0);
}

void suffix_tree_free(SuffixTree *tree) {
    if (tree == NULL) {
        return;
    }

    free_node(tree->root);
    free(tree->text);
    free(tree);
}