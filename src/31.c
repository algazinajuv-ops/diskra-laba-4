#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "tree.h"

Node *newNode(char op, Node *a, Node *b){
Node *root = calloc(1,sizeof(Node));
if(root==NULL){exit(1);}

root->op = op;
root->left = a;
root->right = b;

return root;
}

Node *number(double value){
Node *root = newNode('n',NULL,NULL);
root->value = value;
return root;
}

Node *variable(const char *name){
Node *root = newNode('v',NULL,NULL);

root->name = malloc(strlen(name)+1);
if(root->name==NULL){exit(1);}

strcpy(root->name,name);
return root;
}

void freeTree(Node *root){
if(root==NULL){return;}

freeTree(root->left);
freeTree(root->right);
free(root->name);
free(root);
}

Node *copyTree(const Node *root){
if(root==NULL){return NULL;}
if(root->op=='n'){return number(root->value);}
if(root->op=='v'){return variable(root->name);}

return newNode(root->op,
    copyTree(root->left),
    copyTree(root->right));
}

int sameTree(const Node *a, const Node *b){
if(a==NULL || b==NULL){return a==b;}
if(a->op!=b->op){return 0;}

if(a->op=='n'){return a->value==b->value;}
if(a->op=='v'){return strcmp(a->name,b->name)==0;}

return sameTree(a->left,b->left) &&
       sameTree(a->right,b->right);
}

int isNumber(const Node *root, double value){
return root!=NULL &&
root->op=='n' &&
root->value==value;
}

int calculate(char op, double a, double b, double *result){
double pi = acos(-1.0);

switch(op){
    case '+':
        *result = a+b;
        break;

    case '-':
        *result = a-b;
        break;

    case '*':
        *result = a*b;
        break;

    case '/':
        if(b==0){return 0;}
        *result = a/b;
        break;

    case '^':
        if(a==0 && b<=0){return 0;}
        *result = pow(a,b);
        break;

    case '~':
        *result = -a;
        break;

    case '#':
        if(a==0){return 0;}
        *result = 1/a;
        break;

    case 's':
        *result = remainder(a,pi)==0 ? 0 : sin(a);
        break;

    case 'c':
        *result = fabs(remainder(a,pi))==pi/2 ? 0 : cos(a);
        break;

    case 't':
        if(fabs(remainder(a,pi))==pi/2){return 0;}
        *result = remainder(a,pi)==0 ? 0 : tan(a);
        break;

    case 'g':
        if(remainder(a,pi)==0){return 0;}
        *result = fabs(remainder(a,pi))==pi/2 ? 0 : cos(a)/sin(a);
        break;

    case 'l':
        if(a<=0){return 0;}
        *result = log(a);
        break;

    case 'L':
        if(a<=0 || b<=0 || b==1){return 0;}
        *result = log(a)/log(b);
        break;

    default:
        return 0;
}

return isfinite(*result);
}

Node *replaceNumber(Node *a, Node *b, double value){
freeTree(a);
freeTree(b);

return number(value);
}

const Node *termBase(const Node *root, double *coef){
*coef = 1;

if(root->op=='*'){
    if(root->left->op=='n'){
        *coef = root->left->value;
        return root->right;
    }

    if(root->right->op=='n'){
        *coef = root->right->value;
        return root->left;
    }
}

return root;
}

Node *makeNode(char op, Node *a, Node *b){
if(a==NULL || (b==NULL && strchr("+-*/^L",op))){
freeTree(a);
freeTree(b);
return NULL;
}

double result;

if(a->op=='n' && (b==NULL || b->op=='n')){
    if(calculate(op,a->value,b==NULL ? 0 : b->value,&result)){
        return replaceNumber(a,b,result);
    }

    return newNode(op,a,b);
}

if((op=='+' || op=='-') && isNumber(b,0)){
    freeTree(b);
    return a;
}

if(op=='+' && isNumber(a,0)){
    freeTree(a);
    return b;
}

if(op=='-' && isNumber(a,0)){
    freeTree(a);
    return makeNode('~',b,NULL);
}

if(op=='*'){
    if(isNumber(a,0) || isNumber(b,0)){
        return replaceNumber(a,b,0);
    }

    if(isNumber(a,1)){
        freeTree(a);
        return b;
    }

    if(isNumber(b,1)){
        freeTree(b);
        return a;
    }
}

if(op=='/'){
    if(isNumber(b,1)){
        freeTree(b);
        return a;
    }

    if(isNumber(a,0) && !isNumber(b,0)){
        return replaceNumber(a,b,0);
    }

    if(sameTree(a,b)){
        return replaceNumber(a,b,1);
    }
}

if(op=='^'){
    if(isNumber(b,0)){return replaceNumber(a,b,1);
    }

    if(isNumber(b,1)){
        freeTree(b);
        return a;
    }
}

if(op=='+' || op=='-'){
    double ca, cb;

    const Node *baseA = termBase(a,&ca);
    const Node *baseB = termBase(b,&cb);

    if(sameTree(baseA,baseB)){
        Node *base = copyTree(baseA);

        freeTree(a);
        freeTree(b);

        return makeNode('*',
            number(op=='+' ? ca+cb : ca-cb),
            base);
    }
}

if((op=='~' || op=='#') && a->op==op){
    Node *temp = a->left;
    a->left = NULL;

    freeTree(a);
    return temp;
}

return newNode(op,a,b);
}

typedef struct{
const char *str;
int pos;
int error;
} Parser;

void skipSpace(Parser *p){
while(isspace((unsigned char)p->str[p->pos])){
p->pos++;
}
}

int take(Parser *p, char c){
skipSpace(p);

if(p->str[p->pos]!=c){return 0;}

p->pos++;
return 1;
}

int lowerLetter(char c){
return c>='a' && c<='z';
}

Node *expression(Parser *p);
Node *unary(Parser *p);

Node *primary(Parser *p){
skipSpace(p);

if(take(p,'(')){
    Node *root = expression(p);

    if(!take(p,')')){p->error = 1;}
    return root;
}

char c = p->str[p->pos];

if(isdigit((unsigned char)c) || c=='.'){
    char *end;
    double value = strtod(p->str+p->pos,&end);

    if(end==p->str+p->pos || !isfinite(value)){
        p->error = 1;
        return NULL;
    }

    p->pos = end-p->str;

    return number(value);
}

if(lowerLetter(c)){
    int start = p->pos;

    while(lowerLetter(p->str[p->pos]) ||
          p->str[p->pos]=='_'){
        p->pos++;
    }

    int len = p->pos-start;
    char name[len+1];

    memcpy(name,p->str+start,len);
    name[len] = '\0';

    if(strcmp(name,"c_e")==0){
        return number(exp(1.0));
    }

    if(strcmp(name,"c_pi")==0){
        return number(acos(-1.0));
    }

    if(strchr(name,'_')){
        p->error = 1;
        return NULL;
    }

    if(!take(p,'(')){
        return variable(name);
    }

    char op = 0;

    if(strcmp(name,"sin")==0){op = 's';}
    if(strcmp(name,"cos")==0){op = 'c';}
    if(strcmp(name,"tg")==0){op = 't';}
    if(strcmp(name,"ctg")==0){op = 'g';}
    if(strcmp(name,"ln")==0){op = 'l';}
    if(strcmp(name,"log")==0){op = 'L';}

    if(op==0){
        p->error = 1;
        return NULL;
    }

    Node *a = expression(p);
    Node *b = NULL;

    if(op=='L'){
        if(!take(p,',')){p->error = 1;}
        else{b = expression(p);}
    }

    if(!take(p,')')){p->error = 1;}

    return makeNode(op,a,b);
}

p->error = 1;
return NULL;
}

Node *power(Parser *p){
Node *a = primary(p);

if(take(p,'^')){
    a = makeNode('^',a,unary(p));
}

return a;
}

Node *unary(Parser *p){
if(take(p,'~') || take(p,'-')){
return makeNode('~',unary(p),NULL);
}

if(take(p,'#')){
    return makeNode('#',unary(p),NULL);
}

if(take(p,'+')){
    return unary(p);
}

return power(p);
}

Node *product(Parser *p){
Node *a = unary(p);

while(!p->error){
    if(take(p,'*')){
        a = makeNode('*',a,unary(p));
    }
    else if(take(p,'/')){
        a = makeNode('/',a,unary(p));
    }
    else{break;}
}

return a;
}

Node *sum(Parser *p){
Node *a = product(p);

while(!p->error){
    if(take(p,'+')){
        a = makeNode('+',a,product(p));
    }
    else if(take(p,'-')){
        a = makeNode('-',a,product(p));
    }
    else{break;}
}

return a;
}

Node *expression(Parser *p){
Node *a = sum(p);

while(!p->error && take(p,'`')){
    skipSpace(p);

    int start = p->pos;

    while(lowerLetter(p->str[p->pos])){
        p->pos++;
    }

    int len = p->pos-start;

    if(len==0 || a==NULL){
        p->error = 1;
        break;
    }

    char name[len+1];

    memcpy(name,p->str+start,len);
    name[len] = '\0';

    Node *d = derivative(a,name);

    freeTree(a);
    a = d;
}

return a;
}

Node *buildTree(const char *str){
Parser p = {str,0,0};

Node *root = expression(&p);

skipSpace(&p);

if(p.error || p.str[p.pos]!='\0'){
    freeTree(root);
    return NULL;
}

return root;
}

Node *readTree(void){
char str[4096];

printf("введите выражение: ");

if(fgets(str,sizeof(str),stdin)==NULL){
    return NULL;
}
Node *root = buildTree(str);

if(root==NULL){
    printf("некорректное выражение\n");
}

return root;
}

void printTree(const Node *root){
if(root==NULL){return;}

if(root->op=='n'){
    printf("%.12g",root->value);
    return;
}

if(root->op=='v'){
    printf("%s",root->name);
    return;
}

if(strchr("+-*/^",root->op)){
    printf("(");
    printTree(root->left);
    printf("%c",root->op);
    printTree(root->right);
    printf(")");

    return;
}

const char *name = "";

switch(root->op){
    case '~': name = "~"; break;
    case '#': name = "#"; break;
    case 's': name = "sin"; break;
    case 'c': name = "cos"; break;
    case 't': name = "tg"; break;
    case 'g': name = "ctg"; break;
    case 'l': name = "ln"; break;
    case 'L': name = "log"; break;
}

printf("%s(",name);
printTree(root->left);

if(root->right!=NULL){
    printf(",");
    printTree(root->right);
}

printf(")");
}

void task31(){
Node *root = readTree();

if(root!=NULL){
    printf("редуцированное дерево: ");
    printTree(root);
    printf("\n");

    freeTree(root);
}

validateTasks();
}
