#include <iostream>
using namespace std;

/*
Every variable is stored at a specific memory address. A pointer is a data type (typically 8 bytes on 64-bit systems) whose value is a memory address rather than the actual data itself.

The number of asterisks (*) indicates the level of indirection, or how many dereferences (hops) are needed to reach the underlying data value.

For example:

int* → points directly to an int (1 hop)
int** → points to an int* (2 hops)
int*** → points to an int** (3 hops)

*/

void basicPointerDereferencing()
{
    int x = 10;

    int *p = &x;      // p is pointer which holds address of integer
    int **pp = &p;    // pp is pointer which holds address of int*
    int ***ppp = &pp; // ppp is pointer which holds address of int**

    cout << "size of x integer: " << sizeof(x) << endl;   // 4 Bytes
    cout << "size of pointer p: " << sizeof(p) << endl;   // 8 Bytes
    cout << "size of pointer pp: " << sizeof(pp) << endl; // 8 Bytes

    // Dereferencing pointers

    /*
    cout << x << endl;      // 10
    cout << p << endl;      // address of x
    cout << *p << endl;     // fetching data stored in address i.e 10
    cout << pp << endl;     // address of p
    cout << *(pp) << endl;  // address of x
    cout << **(pp) << endl; // fetching data stored i.e 10

    **pp = 54; // modifying data
    cout << x << endl;
    *p = 44;
    cout << x << endl;

    */

    int arr[] = {10, 20, 30};
    int *ptr = arr;

    /*
    Post-increment works as:
        The post-increment operator returns the pointer's old value and then increments the pointer.
        Therefore cout << ptr++ prints the current address, and after the statement finishes, ptr holds the next address.

        post increment operator is overloaded operator, so that overloaded function return older value of ptr and internally increment
        is correct only when discussing user-defined classes with an overloaded operator++(int).

    */
    cout << ptr << endl;
    cout << ptr++ << " " << ptr << endl;
    cout << *ptr++ << " " << *ptr << endl;
}

void bad(int *p) { p = new int(5); }       // changes the COPY of p
void good(int **pp) { *pp = new int(15); } // changes the ORIGINAL p
void goodRef(int *&p) { p = new int(25); } // changes the ORIGINAL p, because pointer is passed as reference

// Why would you ever need int**?

// This is the real reason its confusing, and it comes down to one rule:
// C++ passes arguments by value, so a function gets a copy.

void fun()
{
    int *q = nullptr;
    bad(q); // q is still nullptr
    // cout<<*q<<endl; // nullptr
    good(&q); // q now points to a new int
    cout << *q << endl;

    // To let a function change an int, pass int*.
    // To let a function change an int* (where it points), pass int**.

    // IMP NOTE : So the rule is: to modify something of type T, pass T*. Here T is int*, so you pass int**.

    goodRef(q);
    cout << *q << endl;
}

// IMP NOTE :To modify something of type T, pass T*. Here T is int*, so you pass int**. so changes directly happens in original array not in copy
void alloc1DArray(int **arr, int n)
{
    // changes in orignal array
    *arr = new int[n]; // allocated memory for n elements of type integer

    // or
    // *arr = (int *)malloc(sizeof(int) * n);
}

void alloc2DArray(int ***arr, int row, int col)
{
    // Step 1 : allocate memory for n rows (elements) of type int* which will hold address colums
    *arr = new int *[row];
    // or
    // *arr = (int **)malloc(sizeof(int *) * row);

    // Step 2 : allocate memory for m columns of each rows
    for (int i = 0; i < row; i++)
    {
        (*arr)[i] = new int[col];
        // (*arr)[i] = (int *)malloc(sizeof(int) * col);
    }

    // *arr        // original arr2D
    // (*arr)[i]   // arr2D[i]   if write *arr[i] -->  Because [] has higher precedence than *, it becomes *(arr[i]) which is wrong
    // (*arr)[i][j]// arr2D[i][j]
}

void dealloc2DArray(int ***arr, int row, int col)
{
    for (int i = 0; i < row; i++)
    {
        delete[] (*arr)[i];
        // or
        // free((*arr)[i]);
        (*arr)[i] = nullptr;
    }

    delete[] *arr;
    // free(*arr);
    *arr = nullptr;
}

void fun2()
{
    int x = 10, y = 20;

    // easy way to remember is read from right to left

    // const data and not const pointer
    // both are identical reading : ptr and ptr2 are pointer which points to constant data of type integer
    const int *ptr = &x;
    int const *ptr2 = &x;

    // Pointer can point somewhere else
    ptr = &y;
    ptr2 = &y;

    // Data cannot be changed through pointer
    // *ptr = 11; //NA
    // *ptr2 = 21; //NA

    // Non-constant data and constant pointer
    //  ptr3 is constant pointer which points to non const data
    int *const ptr3 = &x;
    // data can be chagned but pointer can't point somewhere else
    *ptr3 = 51; // Allowed
    // ptr3 = &y; // Not allowed

    // Const Pointer to Const Data
    // both are same
    const int *const ptr4 = &x;
    int const *const ptr5 = &x;
    // data can't change and pointer can't point somewhere else
}

struct Node
{
    int data;
    Node *next;

    Node(int val) : data(val), next(nullptr)
    {
    }
};

Node *insertFirst(Node *head, int value)
{
    if (!head)
        return new Node(value);

    Node *newNode = new Node(value);
    newNode->next = head;

    return newNode;
}

void insertFirst(Node **head, int value)
{
    if (*head == nullptr)
    {
        *head = new Node(value);
        return;
    }

    Node *newNode = new Node(value);
    newNode->next = *head;
    *head = newNode;
}

void fun3()
{
    Node *head = nullptr;

    head = insertFirst(head, 10);
    head = insertFirst(head, 20);
    insertFirst(&head, 30); // overloaded

    cout << head->data << " -> " << head->next->data << "-> " << head->next->next->data << endl;
}

int main()
{
    // basicPointerDereferencing();
    fun();
    fun2();
    fun3();

    int row = 3, col = 4;
    int *arr1D = nullptr;
    alloc1DArray(&arr1D, row);
    arr1D[0] = 11;
    arr1D[1] = 21;
    cout << arr1D[0] << " " << arr1D[1] << " " << arr1D[2] << endl;

    delete[] arr1D;

    int **arr2D = nullptr;
    alloc2DArray(&arr2D, row, col);

    arr2D[0][0] = 1;
    arr2D[0][1] = 2;
    arr2D[0][2] = 3;
    arr2D[0][3] = 4;
    arr2D[1][0] = 5;

    cout << arr2D[0][3] << endl;

    dealloc2DArray(&arr2D, row, col);

    return 0;
}