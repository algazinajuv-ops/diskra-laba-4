#include <stdio.h>
#include <string.h>
#include "tree.h"

Node *derivative(const Node *root, const char *name){
if(root->op=='n'){return number(0);}

if(root->op=='v'){
    return number(strcmp(root->name,name)==0);
}

const Node *a = root->left;
const Node *b = root->right;

switch(root->op){
    case '+':
    case '-':
        return makeNode(root->op,
            derivative(a,name),
            derivative(b,name));

    case '*':
        return makeNode('+',
            makeNode('*',derivative(a,name),copyTree(b)),
            makeNode('*',copyTree(a),derivative(b,name)));

    case '/':
        return makeNode('/',
            makeNode('-',
                makeNode('*',derivative(a,name),copyTree(b)),
                makeNode('*',copyTree(a),derivative(b,name))),
            makeNode('^',copyTree(b),number(2)));

    case '~':
        return makeNode('~',derivative(a,name),NULL);

    case '#':
        return makeNode('/',
            makeNode('~',derivative(a,name),NULL),
            makeNode('^',copyTree(a),number(2)));

    case '^':
        if(b->op=='n'){
            return makeNode('*',
                makeNode('*',copyTree(b),
                    makeNode('^',copyTree(a),
                        number(b->value-1))),
                derivative(a,name));
        }

        return makeNode('*',copyTree(root),
            makeNode('+',
                makeNode('*',derivative(b,name),
                    makeNode('l',copyTree(a),NULL)),
                makeNode('/',
                    makeNode('*',copyTree(b),derivative(a,name)),
                    copyTree(a))));

    case 's':
        return makeNode('*',
            makeNode('c',copyTree(a),NULL),
            derivative(a,name));

    case 'c':
        return makeNode('*',
            makeNode('~',
                makeNode('s',copyTree(a),NULL),NULL),
            derivative(a,name));

    case 't':
        return makeNode('/',
            derivative(a,name),
            makeNode('^',
                makeNode('c',copyTree(a),NULL),
                number(2)));

    case 'g':
        return makeNode('/',
            makeNode('~',derivative(a,name),NULL),
            makeNode('^',
                makeNode('s',copyTree(a),NULL),
                number(2)));

    case 'l':
        return makeNode('/',
            derivative(a,name),
            copyTree(a));

    case 'L':{
        Node *temp = makeNode('/',
            makeNode('l',copyTree(a),NULL),
            makeNode('l',copyTree(b),NULL));

        Node *result = derivative(temp,name);

        freeTree(temp);
        return result;
    }
}

return NULL;
}

void task32(){
Node *root = readTree();

if(root==NULL){return;}

char name[256];

printf("введите имя переменной: ");

if(scanf("%255s",name)!=1 ||
   strspn(name,"abcdefghijklmnopqrstuvwxyz")!=strlen(name)){
    printf("некорректное имя\n");

    freeTree(root);
    return;
}

Node *result = derivative(root,name);

printf("производная: ");
printTree(result);
printf("\n");

freeTree(result);
freeTree(root);
}
