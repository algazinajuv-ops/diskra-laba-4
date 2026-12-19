#ifndef TREE_H
#define TREE_H

typedef struct Node{
    char op;
    double value;
    char *name;
    struct Node *left, *right;
} Node;

Node *number(double value);
Node *makeNode(char op, Node *a, Node *b);
Node *copyTree(const Node *root);
void freeTree(Node *root);
void printTree(const Node *root);
int calculate(char op, double a, double b, double *result);
Node *buildTree(const char *str);
Node *readTree(void);
Node *derivative(const Node *root, const char *name);

void validateTasks(void);
void task31(void);
void task32(void);
void task33(void);
void task34(void);
void task35(void);

#endif