#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX_LEN 256

int count_words(const char* str);

int main(void) {
    char str[MAX_LEN];
    int k;

    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, "RUS");

    printf("Введите предложение: ");
    if (fgets(str, MAX_LEN, stdin) == NULL) {
        printf("Ошибка чтения строки.\n");
        return 1;
    }

    str[strcspn(str, "\r\n")] = '\0';

    if (str[0] == '\0') {
        printf("Строка пустая.\n");
        return 0;
    }

    k = count_words(str);

    printf("\nВведённое предложение: %s\n", str);
    printf("Количество слов, начинающихся с последней буквы первого слова: %d\n", k);

    return 0;
}

int count_words(const char* str) {
    int i, n, flag;
    char a;
    int found, start, end;

    n = 0;
    flag = 0;
    found = 0;
    start = -1;
    end = -1;

    for (i = 0; str[i] != '\0'; i++) {
        if (isalpha((unsigned char)str[i])) {
            if (!found) {
                start = i;
                found = 1;
            }
            end = i;
        }
        else if (found) {
            break;
        }
    }

    if (!found) {
        return 0;
    }

    a = str[end];

    for (i = 0; str[i] != '\0'; i++) {
        if (isalpha((unsigned char)str[i])) {
            if (!flag) {
                flag = 1;
                if (i != start && str[i] == a) {
                    n++;
                }
            }
        }
        else {
            flag = 0;
        }
    }

    return n;
}
