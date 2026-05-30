/*
Deve conter pelo menos 8 caracteres;
Deve conter pelo menos uma letra maiúscula;
Deve conter pelo menos uma letra minúscula;
Deve conter pelo menos um número;
Deve conter pelo menos um dos seguintes símbolos: !, ?, #, @, $;
Não pode ser um palíndromo, i.e., revertendo-se os caracteres não podemos obter a mesma senha;
Não pode conter nenhuma palavra reservada de um dicionário;


Entrada

A entrada é composta por um inteiro n, seguido por n palavras, que compõem o
dicionário de palavras reservadas. Todas as palavras do dicionário estão em
minúsculas. Por fim, temos a senha digitada pelo usuário. Você pode assumir
que 0 ≤ n ≤ 50 e que cada palavra reservada não possui mais do que 20 
caracteres. A senha digitada pelo usuário possui entre 1 e 50 caracteres.
Você pode assumir que não há caracteres acentuados.



Saída

A saída deve conter ok se a senha digitada satisfaz as normas para uma senha,
ou um subconjunto das mensagens abaixo descrevendo todos os erros encontrados.No caso de mais de uma mensagem de erro, a ordem de impressão deve seguir a ordem abaixo.

    A senha deve conter pelo menos 8 caracteres
    A senha deve conter pelo menos uma letra maiuscula
    A senha deve conter pelo menos uma letra minuscula
    A senha deve conter pelo menos um numero
    A senha deve conter pelo menos um simbolo
    A senha e um palindromo
    A senha nao pode conter palavras reservadas

*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

int checkPalindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    int n=0, isValid = 1, hasUpper = 0, hasLower = 0, hasDigit = 0, hasSymbol = 0;
    char dicionary[50][21], password[51];

    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        scanf("%20s", dicionary[i]);
    }

    scanf("%50s", password);

    //validações
    if(strlen(password) < 8) {
        printf("A senha deve conter pelo menos 8 caracteres\n");
        isValid = 0;
    }

    for(int i = 0; password[i] != '\0'; i++) {
        char current = password[i];

        if(isupper(current)) {
            hasUpper = 1;
        }

        if(islower(current)) {
            hasLower = 1;
        }

        if(isdigit(current)) {
            hasDigit = 1;
        }

        if(strchr("!?#@$", current) != NULL) {
            hasSymbol = 1;
        }
    }

    if(!hasUpper) {
        printf("A senha deve conter pelo menos uma letra maiuscula\n");
        isValid = 0;
    }

    if(!hasLower) {
        printf("A senha deve conter pelo menos uma letra minuscula\n");
        isValid = 0;
    }

    if(!hasDigit) {
        printf("A senha deve conter pelo menos um numero\n");
        isValid = 0;
    }
    
    if(!hasSymbol) {
        printf("A senha deve conter pelo menos um simbolo\n");
        isValid = 0;
    }

    if(checkPalindrome(password) == 1) {
        printf("A senha e um palindromo\n");
        isValid = 0;
    }

    for(int i = 0; i < n; i++) {
      toLowerCase(password);
      toLowerCase(dicionary[i]);

      if(strstr(password, dicionary[i]) != NULL) {
            printf("A senha nao pode conter palavras reservadas\n");
            isValid = 0;
            break;
        }
    }

    if(isValid == 1)
        printf("ok");

    printf("\n");

    return 0;
}