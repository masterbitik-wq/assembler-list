#include <stdio.h>
#include <stdlib.h>

/* Структура узла списка */
struct Node {
    long data;
    struct Node *next;
};

/* Создание нового узла (аналог add_element) */
struct Node* add_element(long value, struct Node* next) {
    struct Node* new_node = malloc(sizeof(struct Node));
    if (!new_node) abort();
    new_node->data = value;
    new_node->next = next;
    return new_node;
}

/* Печать числа с пробелом (аналог print_int) */
void print_int(long x) {
    printf("%ld ", x);
    fflush(stdout);
}

/* Рекурсивный обход с применением функции к каждому элементу (аналог m) */
void m(struct Node* list, void (*func)(long)) {
    if (!list) return;
    func(list->data);
    m(list->next, func);
}

/* Фильтр, возвращающий новый список (аналог f) */
struct Node* f(struct Node* list, struct Node* acc, int (*pred)(long)) {
    if (!list) return acc;
    if (pred(list->data)) {
        acc = add_element(list->data, acc);
    }
    return f(list->next, acc, pred);
}

/* Предикат: проверка на нечётность (аналог p) */
int p(long x) {
    return x & 1;
}

/* Освобождение списка (исправление утечки) */
void free_list(struct Node* list) {
    while (list) {
        struct Node* tmp = list;
        list = list->next;
        free(tmp);
    }
}

int main() {
    long data[] = {4, 8, 15, 16, 23, 42};
    int data_length = sizeof(data) / sizeof(data[0]);

    /* Строим список в правильном порядке (4→8→...→42) */
    struct Node* head = NULL;
    for (int i = data_length - 1; i >= 0; --i) {
        head = add_element(data[i], head);
    }

    /* Вывод исходного списка */
    m(head, print_int);
    printf("\n");   // аналог puts(empty_str)

    /* Фильтрация по нечётности */
    struct Node* filtered = f(head, NULL, p);

    /* Вывод отфильтрованного списка */
    m(filtered, print_int);
    printf("\n");

    /* Освобождение памяти (исправление утечки) */
    free_list(head);
    free_list(filtered);

    return 0;
}