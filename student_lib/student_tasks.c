#include "student_tasks.h"
#include <stdarg.h>
#include <stdbool.h>



// Задание 1: Сумма двух чисел (0.5 балл)
int add(int a, int b) { return a + b; }

// Задание 2: Факториал числа (0.5 балл)
int factorial(int n) {
  if (n == 0) return 1;
  return n * factorial(n - 1);
}

// Задание 3: Проверка на простое число (0.5 балла)
bool isPrime(int n) {
  if (n > 1) {
    for (int i = 2; i < n; i++) {
      if (n % i == 0 ) return false;
    }
    return true;
  }
  return false;
}

// Задание 4: Найти максимальный элемент в массиве (0.5 балл)
int findMax(const int *arr, int size) {
  int mx = arr[0];
  for (int i = 1; i < size; i++) {
    if (arr[i] > mx) mx = arr[i];
  }
  return mx;
}

// Задание 5: Перевернуть строку (0.5 балл)
void reverseString(const char *str, char *reversed) {
  int l = 0;
  while (str[l] != '\0') l++;
  for (int i = 0; i < l; i++) {
    reversed[i] = str[l - i - 1];
  }
  reversed[l] = '\0';
}

// Задание 6: Проверка на палиндром (0.5 балл)
bool isPalindrome(const char *str) {
  int l = 0;
  while (str[l] != '\0') l++;
  for (int i = 0 ; i < l / 2; i++) {
    if (str[i] != str[l - i - 1]) return false;
  }
  return true;
}

// Задание 7: Сортировка массива пузырьком (любой простой алгоритм) (0.5 балла)
void bubbleSort(int *arr, int size) {
  for (int i = 0; i < size - 1; i++) {
    for (int j = 0; j < size - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        int bufer = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = bufer;
      }
    }
  }
}

// Задание 8: Вычисление НОД двух чисел (0.5 балла)
int gcd(int a, int b) {
  while (b != 0) {
    int temp = b;
    b = a % b;
    a = temp;
  }
  return a;
}

// Задание 9: Вычисление числа Фибоначчи (0.5 балла)
unsigned int fibonacci(unsigned int n) {
  return n <= 1 ? n : fibonacci(n - 1) + fibonacci(n - 2);
}

// Задание 10: Перевод числа в шестнадцатеричную строку (0.5 балла)
void intToHexString(unsigned int number, char *hexString) {
  static const char HEX[] = "0123456789ABCDEF";
  if (number == 0u) {
    hexString[0] = '0';
    hexString[1] = '\0';
    return;
  }
  char tmp[sizeof(unsigned int) * 2];
  int len = 0;
  while (number != 0u) {
    tmp[len++] = HEX[number & 0xFu];
    number >>= 4;
  }
  for (int i = 0; i < len; ++i) {
    hexString[i] = tmp[len - 1 - i];
  }
  hexString[len] = '\0';
};

// Задание 11: определить правильность скобочной последовательности (5 баллов)
// Например: '(', ')', NULL -> true; '(', '(', ')', NULL -> false
bool isValidParentheses(char symbol, ...) {
  char stack[128];
  int size = 0;
  va_list arg;
  va_start(arg, symbol); // ставит указатель арг на второй эл(те на вторуюскобку, после объявленной через symbol)

  for (char c = symbol; c != '\0'; c = va_arg(arg, int))
  {
    stack[size] = c;
    size += 1;
  }

  if (size % 2 != 0) return false;
  for (int i = 0; i < size/2; i++)
  {
    for (int j = i + 1; j <= size + 1; j += 2)
    {
      if ((stack[i] == '(' && stack[j] == ')') ||
         (stack[i] == '{' && stack[j] == '}')  ||
         (stack[i] == '[' && stack[j] == ']'))
      {
        break;
      }
      else if (j > size)
      {
        return false;
      }
    }
  }
  return true;
}

// Задание 12: реализовать функцию нормализаци Unix пути (5 баллов)
// Например: "/a/b/../c/./d//" -> "/a/c/d"
void normalizeUnixPath(const char *path, char *normalizedPath) {
  // Реализация функции нормализации пути
  // Путь всегда корректен и начинается с '/'
  return;
}

// Задание 13: реализовать функцию вычисления значения выражения в
// обратной польской нотации (10 баллов)
// Например: "2 3 + 5 *" -> 25
int reversePolishNotation(const char *expression) {
  int stack[128] = {0};
  unsigned int len = 0;
  bool negativ_flag = 0;

  for (int i = 0; expression[i] != '\0'; i++)
  {
    if (expression[i - 1] == '\0' && len == 1)
    {
      return stack[0];
    }
    else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/' )
    {
      switch (expression[i])
      {
        case '+':
          stack[len - 2] = stack[len - 2] + stack[len - 1];
          stack[len - 1] = 0;
          len--; i++;
          continue;
        case '-':
          if (expression[i+1] == ' ' || expression[i+1] == '\0')
          {
            stack[len - 2] = stack[len - 2] - stack[len - 1];
            stack[len - 1] = 0;
            len--; i++;
            continue;
          }
          else
          {
            negativ_flag = 1;
            continue;
          }
        case '*':
          stack[len - 2] = stack[len - 2] * stack[len - 1];
          stack[len - 1] = 0;
          len--; i++;
          continue;
        case '/':
          if (stack[len - 1] == 0)
          {
            stack[len - 2] = 0;
          }
          else
          {
            stack[len - 2] = stack[len - 2] / stack[len - 1];
            stack[len - 1] = 0;
            len--; i++;
            continue;
          }
        case '\0' || ' ':
          break;
      }
    }
    else
    {
      while (expression[i] != ' ' && expression[i] != '\0')
      {
        stack[len] = (int)(expression[i] - '0') + stack[len] * 10;
        i++;
      }
      if (negativ_flag) stack[len] *= -1;
      negativ_flag = 0;
      len++;
    }
  }
  return stack[0];
}
