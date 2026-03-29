#include<stdio.h>

int main(){
    char t='%';
    printf("#include<stdio.h>\nint main() {\n    int a, b, sum;\n");
    printf("    scanf(\"%%d%%d\", &a, &b);\n",'%');
    printf("    sum = a + b;\n");
    printf("    printf(\"%%d + %%d = %%d\", a, b, sum);\n");
    printf("    return 0;\n}\n");

    return 0;
}