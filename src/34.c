#include <stdio.h>
#include <math.h>

long double zetaEven(int k){
int n = 2*k;

long double b[n+1], invFact[n+2];

invFact[0] = 1;

for(int i=1; i<=n+1; i++){
    invFact[i] = invFact[i-1]/i;
}

b[0] = 1;

for(int i=1; i<=n; i++){
    b[i] = 0;

    for(int j=0; j<i; j++){
        b[i] -= b[j]*invFact[i-j+1];
    }

    if(i>1 && i%2!=0){
        b[i] = 0;
    }
}

long double result = b[n]*powl(2*acosl(-1.0L),n)/2;

return k%2==0 ? -result : result;
}

void task34(){
int k;

printf("введите k (1-12): ");

if(scanf("%d",&k)!=1 || k<1 || k>12){
    printf("некорректный ввод\n");
    return;
}

printf("значение дзета-функции: %.15Lf\n",zetaEven(k));
}