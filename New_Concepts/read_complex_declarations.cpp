#include <iostream>
using namespace std;

// Rules to read Declaration:
/*
Start at the variable name and follow these rules:
1. Go right whenever possible.
2. If you cannot go right, go left.
3. Parentheses have the highest priority: resolve the innermost parentheses first.
4. Continue outward until you reach the base type (int, char, void, etc.).
*/

int add(int a, int b)
{
    return a + b;
}

int mult(int a, int b)
{
    return a * b;
}

int sub(int a, int b)
{
    return a - b;
}

void basics()
{
    int x;      // x is integer
    char ch;    // ch is character
    int *p;     // p is pointer to integer
    char *cptr; // cptr is pointer to character

    // array of pointers
    char *name[2]; // name is an array of 2 elements of pointer to character

    int arr[] = {1, 4, 5, 8, 10};
    // pointer to an array
    int (*ptr)[5]; // ptr is pointer to array of 5 elements of interger
    ptr = &arr;

    // Function pointers i.e pointer to a function
    int (*func)(int, int); // func is pointer to a function which accepts 2 integer and returns an integer
    func = add;

    int res = func(4, 5);
    cout << res << endl;

    // arrFunPtr is an array of pointer to function accepting 2 interger and returns integer
    int (*arrFunPtr[3])(int, int) = {add, mult, sub};
    res = arrFunPtr[0](2, 4); // 6
    cout << res << endl;
    res = arrFunPtr[1](2, 4); // 8
    cout << res << endl;
    res = arrFunPtr[2](2, 4); // -2
    cout << res << endl;
}

int main()
{
    const char *name = "Hello";
    const char *options[] = {"Yes", "No"};
    basics();
    return 0;
}