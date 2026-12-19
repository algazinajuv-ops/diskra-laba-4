#include <stdio.h>
#include <math.h>
#include "tree.h"

#define SIZE 16

typedef struct{
int n;
double a[SIZE];
} Series;

Series constant(double value){
Series r = {SIZE,{value}};
return r;
}

Series addSeries(Series a, Series b, int sign){
Series r = {a.n<b.n ? a.n : b.n,{0}};

for(int i=0; i<r.n; i++){
    r.a[i] = a.a[i]+sign*b.a[i];
}

return r;
}

Series multiplySeries(Series a, Series b){
Series r = {a.n<b.n ? a.n : b.n,{0}};

for(int i=0; i<r.n; i++){
    for(int j=0; j<=i; j++){
        r.a[i] += a.a[j]*b.a[i-j];
    }
}

return r;
}

Series divideSeries(Series a, Series b){
int n = a.n<b.n ? a.n : b.n;
int k = 0;

while(k<n && b.a[k]==0){
    if(a.a[k]!=0){
        return (Series){0,{0}};
    }

    k++;
}

if(k==n){
    return (Series){0,{0}};
}

Series r = {n-k,{0}};

for(int i=0; i<r.n; i++){
    double value = a.a[i+k];

    for(int j=1; j<=i; j++){
        value -= b.a[k+j]*r.a[i-j];
    }

    r.a[i] = value/b.a[k];
}

return r;
}

Series expSeries(Series a){
Series r = {a.n,{exp(a.a[0])}};

for(int i=1; i<r.n; i++){
    for(int j=1; j<=i; j++){
        r.a[i] += j*a.a[j]*r.a[i-j];
    }

    r.a[i] /= i;
}

return r;
}

Series logSeries(Series a){
if(a.n==0 || a.a[0]<=0){
return (Series){0,{0}};
}

Series d = {a.n-1,{0}};

for(int i=0; i<d.n; i++){
    d.a[i] = (i+1)*a.a[i+1];
}

d = divideSeries(d,a);

Series r = {a.n,{log(a.a[0])}};

for(int i=1; i<r.n; i++){
    r.a[i] = d.a[i-1]/i;
}

return r;
}

void trigSeries(Series a, Series *s, Series *c){
*s = (Series){a.n,{sin(a.a[0])}};
*c = (Series){a.n,{cos(a.a[0])}};

for(int i=1; i<a.n; i++){
    for(int j=1; j<=i; j++){
        s->a[i] += j*a.a[j]*c->a[i-j];
        c->a[i] -= j*a.a[j]*s->a[i-j];
    }

    s->a[i] /= i;
    c->a[i] /= i;
}
}

Series treeSeries(const Node *root){
if(root->op=='n'){
return constant(root->value);
}

if(root->op=='v'){
    Series r = constant(0);
    r.a[1] = 1;

    return r;
}

Series a = treeSeries(root->left);
Series b = constant(0);

if(root->right!=NULL){
    b = treeSeries(root->right);
}

if(a.n==0 || b.n==0){
    return (Series){0,{0}};
}

Series s,c;

switch(root->op){
    case '+':
        return addSeries(a,b,1);

    case '-':
        return addSeries(a,b,-1);

    case '*':
        return multiplySeries(a,b);

    case '/':
        return divideSeries(a,b);

    case '~':
        return multiplySeries(constant(-1),a);

    case '#':
        return divideSeries(constant(1),a);

    case '^':
        return expSeries(multiplySeries(b,logSeries(a)));

    case 'l':
        return logSeries(a);

    case 'L':
        return divideSeries(logSeries(a),logSeries(b));

    case 's':
    case 'c':
    case 't':
    case 'g':
        trigSeries(a,&s,&c);

        if(root->op=='s'){return s;}
        if(root->op=='c'){return c;}
        if(root->op=='t'){return divideSeries(s,c);}

        return divideSeries(c,s);
}

return (Series){0,{0}};
}

void validateTasks(){
const char *expr[] = {
"x/(1-x-x*x)",
"(1-(1-4*x)^0.5)/(2*x)",
"x/(c_e^x-1)",
"~ln(1-x)/(1-x)",
"c_e^(c_e^x-1)",
"(1+sin(x))/cos(x)",
"x/ln(1+x)",
"1/(1-4*x)",
"c_e^(cos(sin(x))-1)",
"c_e^(~x)/(1-x)"
};

int egf[] = {0,0,1,0,1,1,1,0,1,1};

double expected[10][7] = {
    {0,1,1,2,3,5,8},
    {1,1,2,5,14,42,132},
    {1,-0.5,1.0/6,0,-1.0/30,0,1.0/42},
    {0,1,1.5,11.0/6,25.0/12,137.0/60,49.0/20},
    {1,1,2,5,15,52,203},
    {1,1,1,2,5,16,61},
    {1,0.5,-1.0/6,0.25,-19.0/30,9.0/4,-863.0/84},
    {1,4,16,64,256,1024,4096},
    {1,0,-1,0,8,0,-127},
    {1,0,1,2,9,44,265}
};

for(int i=0; i<10; i++){
    Node *root = buildTree(expr[i]);

    if(root==NULL){
        printf("%d: ошибка\n",i+21);
        continue;
    }

    Series r = treeSeries(root);

    freeTree(root);

    if(r.n<7){
        printf("%d: ошибка\n",i+21);
        continue;
    }

    double fact = 1;
    int ok = 1;

    printf("%d: ",i+21);

    for(int j=0; j<7; j++){
        if(j>0){fact *= j;}

        double value = r.a[j]*(egf[i] ? fact : 1);

        if(!isfinite(value) || fabs(value-expected[i][j])>1e-8){
            ok = 0;
        }

        printf("%.8g ",value);
    }
    printf("%s\n",ok ? "OK" : "ERROR");
}
}
