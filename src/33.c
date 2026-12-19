#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "tree.h"

typedef struct Trie{
struct Trie *next[26];
double value;
int used;
} Trie;

Trie *newTrie(){
return calloc(1,sizeof(Trie));
}

int insert(Trie *root, const char *name, double value){
if(*name=='\0' ||
strspn(name,"abcdefghijklmnopqrstuvwxyz")!=strlen(name)){
return 0;
}

while(*name){
    int i = *name-'a';

    if(root->next[i]==NULL){
        root->next[i] = newTrie();

        if(root->next[i]==NULL){return 0;}
    }

    root = root->next[i];
    name++;
}

root->value = value;
root->used = 1;

return 1;
}

int find(Trie *root, const char *name, double *value){
while(root!=NULL && *name){
root = root->next[*name-'a'];
name++;
}

if(root==NULL || !root->used){return 0;}

*value = root->value;

return 1;
}

void freeTrie(Trie *root){
if(root==NULL){return;}

for(int i=0; i<26; i++){
    freeTrie(root->next[i]);
}

free(root);
}

int evalTree(const Node *root, Trie *vars, double *result){
if(root==NULL){return 0;}

if(root->op=='n'){
    *result = root->value;
    return 1;
}

if(root->op=='v'){
    return find(vars,root->name,result);
}

double a, b = 0;

if(!evalTree(root->left,vars,&a)){
    return 0;
}

if(root->right!=NULL &&
   !evalTree(root->right,vars,&b)){
    return 0;
}

return calculate(root->op,a,b,result);
}

void task33(){
Node *root = readTree();

if(root==NULL){return;}

Trie *vars = newTrie();
int n;

printf("введите количество переменных: ");

if(vars==NULL || scanf("%d",&n)!=1 || n<0){
    printf("ошибка\n");

    freeTree(root);
    freeTrie(vars);
    return;
}

for(int i=0; i<n; i++){
    char name[256];
    double value;

    printf("имя и значение: ");

    if(scanf("%255s%lf",name,&value)!=2 ||
       !isfinite(value) ||
       !insert(vars,name,value)){
        printf("ошибка ввода\n");

        freeTree(root);
        freeTrie(vars);
        return;
    }
}

double result;

if(evalTree(root,vars,&result)){
    printf("результат: %.12g\n",result);
}
else{
    printf("невозможно вычислить выражение\n");
}

freeTree(root);
freeTrie(vars);
}