#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "tree.h"

int main(){
#ifdef _WIN32
SetConsoleOutputCP(CP_UTF8);
SetConsoleCP(CP_UTF8);
#endif

int taskNumber;

printf("    menu\n");

for(int i=31; i<=35; i++){
    printf("%d. номер %d\n",i,i);
}

printf("0. выход\n");
printf("выберите номер: ");

if(scanf("%d",&taskNumber)!=1){
    return 1;
}

int c;

while((c=getchar())!='\n' && c!=EOF){}

switch(taskNumber){
    case 31:
        task31();
        break;

    case 32:
        task32();
        break;

    case 33:
        task33();
        break;

    case 34:
        task34();
        break;

    case 35:
        task35();
        break;

    case 0:
        return 0;

    default:
        printf("некорректный номер задачи\n");
        return 1;
}

return 0;
}