/* avlset.c — упорядоченное множество целых чисел на бинарном дереве поиска.
 * Уровень 4/10: BST без балансировки. Слева ключи меньше, справа — больше.
 * Сложность операций O(h), где h — высота дерева. */

#include "avlset.h"
#include <stdlib.h>

struct Node {
    int32_t key;
    struct Node *left;
    struct Node *right;
};

struct AvlSet {
    struct Node *root;   /* NULL — множество пустое */
};

/* Создать узел-лист. */
static struct Node *node_create(int32_t key) {
    struct Node *node = malloc(sizeof(*node));
    if (node == NULL) {
        return NULL;
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Освободить поддерево: сначала дети, потом сам узел. */
static void node_free_all(struct Node *node) {
    if (node == NULL) {
        return;
    }
    node_free_all(node->left);
    node_free_all(node->right);
    free(node);
}

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (set == NULL) {
        return;
    }
    node_free_all(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (set == NULL) {
        return;
    }
    avlset_clear(set);
    free(set);
}

/* Вставка: спуск от корня, дубликаты игнорируются. */
void avlset_insert(AvlSet *set, int32_t key) {
    if (set == NULL) {
        return;
    }
    if (set->root == NULL) {
        set->root = node_create(key);
        return;
    }

    struct Node *cur = set->root;
    while (1) {
        if (key == cur->key) {
            return;                    /* такой ключ уже есть */
        }
        if (key < cur->key) {
            if (cur->left == NULL) {
                cur->left = node_create(key);
                return;
            }
            cur = cur->left;
        } else {
            if (cur->right == NULL) {
                cur->right = node_create(key);
                return;
            }
            cur = cur->right;
        }
    }
}

/* Удаление: лист или один ребёнок — заменяем ребёнком;
 * два ребёнка — копируем ключ преемника и удаляем преемника. */
void avlset_delete(AvlSet *set, int32_t key) {
    if (set == NULL) {
        return;
    }

    struct Node *parent = NULL;
    struct Node *cur = set->root;

    while (cur != NULL && cur->key != key) {
        parent = cur;
        cur = (key < cur->key) ? cur->left : cur->right;
    }
    if (cur == NULL) {
        return;                        /* ключа нет */
    }

    if (cur->left == NULL || cur->right == NULL) {
        /* Не больше одного ребёнка. */
        struct Node *child = (cur->left != NULL) ? cur->left : cur->right;

        if (parent == NULL) {
            set->root = child;
        } else if (parent->left == cur) {
            parent->left = child;
        } else {
            parent->right = child;
        }
        free(cur);
    } else {
        /* Два ребёнка: ищем минимум в правом поддереве (преемник). */
        struct Node *succ_parent = cur;
        struct Node *succ = cur->right;

        while (succ->left != NULL) {
            succ_parent = succ;
            succ = succ->left;
        }

        cur->key = succ->key;

        if (succ_parent->left == succ) {
            succ_parent->left = succ->right;
        } else {
            succ_parent->right = succ->right;
        }
        free(succ);
    }
}

/* Проверка наличия ключа. */
bool avlset_exists(const AvlSet *set, int32_t key) {
    if (set == NULL) {
        return false;
    }

    const struct Node *cur = set->root;
    while (cur != NULL) {
        if (key == cur->key) {
            return true;
        }
        cur = (key < cur->key) ? cur->left : cur->right;
    }
    return false;
}

/* Следующий элемент: минимальный ключ, строго больший key. */
bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL) {
        return false;
    }

    const struct Node *cur = set->root;
    bool found = false;
    int32_t best = 0;

    while (cur != NULL) {
        if (cur->key > key) {
            best = cur->key;           /* кандидат */
            found = true;
            cur = cur->left;           /* ищем ещё меньше */
        } else {
            cur = cur->right;
        }
    }

    if (found && result != NULL) {
        *result = best;
    }
    return found;
}

/* Предыдущий элемент: максимальный ключ, строго меньший key. */
bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL) {
        return false;
    }

    const struct Node *cur = set->root;
    bool found = false;
    int32_t best = 0;

    while (cur != NULL) {
        if (cur->key < key) {
            best = cur->key;           /* кандидат */
            found = true;
            cur = cur->right;          /* ищем ещё больше */
        } else {
            cur = cur->left;
        }
    }

    if (found && result != NULL) {
        *result = best;
    }
    return found;
}

/* Команды уровней 8–10: не реализованы - это заглушки */
bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0;
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}
