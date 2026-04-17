conversion logic, evaluation logic, and operator handling.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef struct {
    int items[MAX];
    int top;
} Stack;

void init(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, int val) {
    if (s->top == MAX - 1) {
        printf("Stack Overflow\n");
    } else {
        s->items[++s->top] = val;
    }
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        return -1;
    } else {
        return s->items[s->top--];
    }
}

int precedence(char op) {
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/');
}

void infixToPostfix(char infix[], char postfix[]) {
    Stack s;
    init(&s);
    int i, j = 0;
    char ch, x;

    for (i = 0; infix[i] != '\0'; i++) {
        ch = infix[i];

        if (isalpha(ch) || isdigit(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(&s, ch);
        } else if (ch == ')') {
            while ((x = pop(&s)) != '(') {
                postfix[j++] = x;
            }
        } else if (isOperator(ch)) {
            while (!isEmpty(&s) && precedence(s.items[s.top]) >= precedence(ch)) {
                postfix[j++] = pop(&s);
            }
            push(&s, ch);
        }
    }

    while (!isEmpty(&s)) {
        postfix[j++] = pop(&s);
    }

    postfix[j] = '\0';
}

int evaluatePostfix(char postfix[]) {
    Stack s;
    init(&s);
    int i, val, a, b, result;

    for (i = 0; postfix[i] != '\0'; i++) {
        if (isdigit(postfix[i])) {
            push(&s, postfix[i] - '0');
        } else {
            a = pop(&s);
            b = pop(&s);

            switch (postfix[i]) {
                case '+': result = b + a; break;
                case '-': result = b - a; break;
                case '*': result = b * a; break;
                case '/': result = b / a; break;
            }

            push(&s, result);
        }
    }

    return pop(&s);
}

int main() {
    char infix[MAX], postfix[MAX];
    int result;

    printf("Enter an infix expression (e.g., 3+4*2/(1-5)): ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);

    result = evaluatePostfix(postfix);
    printf("Result of the expression: %d\n", result);

    return 0;