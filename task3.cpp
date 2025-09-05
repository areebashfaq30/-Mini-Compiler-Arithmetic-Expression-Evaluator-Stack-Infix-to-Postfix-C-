#include <iostream>
using namespace std;

char stackOp[100];   // operator stack
int topOp = -1;

int stackVal[100];   // value stack
int topVal = -1;

// push aur pop functions (operators ke liye)
void pushOp(char c)
{
    stackOp[++topOp] = c;
}
char popOp() 
{
    return stackOp[topOp--];
}

// push aur pop functions (values ke liye)
void pushVal(int x)
{
    stackVal[++topVal] = x;
}
int popVal() 
{
    return stackVal[topVal--];
}

// operator ki priority
int priority(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    return 0;
}

// Infix → Postfix
void infixToPostfix(char infix[], char postfix[]) 
{
    int i = 0, k = 0;
    while (infix[i] != '\0') 
    {
        char c = infix[i];

        // number
        if (c >= '0' && c <= '9') 
        {
            postfix[k++] = c;
        }
        // (
        else if (c == '(') 
        {
            pushOp(c);
        }
        // )
        else if (c == ')')
        {
            while (topOp != -1 && stackOp[topOp] != '(') 
            {
                postfix[k++] = popOp();
            }
            popOp(); // '(' ko nikal do
        }
        // operator
        else {
            while (topOp != -1 && priority(stackOp[topOp]) >= priority(c)) 
            {
                postfix[k++] = popOp();
            }
            pushOp(c);
        }
        i++;
    }

    // bache huwe operators
    while (topOp != -1) 
    {
        postfix[k++] = popOp();
    }
    postfix[k] = '\0';
}

// Postfix evaluate
int evaluatePostfix(char postfix[])
{
    int i = 0;
    while (postfix[i] != '\0') 
    {
        char c = postfix[i];

        if (c >= '0' && c <= '9') 
        {
            pushVal(c - '0');  // char to int
        }
        else {
            int b = popVal();
            int a = popVal();
            if (c == '+') pushVal(a + b);
            if (c == '-') pushVal(a - b);
            if (c == '*') pushVal(a * b);
            if (c == '/') pushVal(a / b);
        }
        i++;
    }
    return popVal();
}

// Main
int main()
{
    char infix[100], postfix[100];

    cout << "Enter Expression example: (3+5)*2): ";
    cin >> infix;

    infixToPostfix(infix, postfix);

    cout << "Postfix: " << postfix << endl;

    int result = evaluatePostfix(postfix);
    cout << "Result: " << result << endl;

    return 0;
}
