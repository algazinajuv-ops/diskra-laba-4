#include <stdio.h>
#include <math.h>

double zetaThree(double eps){
int maxN = 100000000;

double h = 0;
double result = 0;

if((log(maxN)+2)/(2*maxN)>eps){
    return -1;
}

for(int n=1; n<=maxN; n++){
    h += 1.0/n;
    result += h/((double)n*n);

    if(n==maxN ||
       (n%1024==0 && (log(n)+2)/(2*n)<=eps)){
        return result/2;
    }
}

return -1;
}

void task35(){
double eps;

printf("введите точность: ");

if(scanf("%lf",&eps)!=1 ||
   !isfinite(eps) || eps<=0){
    printf("некорректный ввод\n");
    return;
}

double result = zetaThree(eps);

if(result<0){
    printf("слишком маленькая точность\n");
    return;
}

printf("значение дзета-функции: %.15g\n",result);
}