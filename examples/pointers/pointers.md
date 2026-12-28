## Pointers

### Declare pointers
You declare a pointer by specifying a name for it and a data type. 
The data type indicates what type of variable the pointer will hold 
memory address of. 

These are all valid, white space is not significant:
`data-type * name;`
`data-type *name;`
`data-type* name;`

```c
int *ip;
```

Gets a little more weird when you declare multiple pointers 
in the same statement:

```c
int *foo *bar; /* two pointers. */
int *baz quux; /* A pointer and an integer variable. */
```

### Declare pointers
You can initialize a pointer when you first declare it by specifying
a variable address to store it in.

```c
int i;
int *ip = &i;
```

Things can get a little confusing, so let's make a scenario in which
we want to change assignments to a pointer:

```c 
int i, j; /* we declare two ints */
int *ip = &i; /* ip now holds the address of i */
ip = &j; /* ip now holds the address of j */
*ip = &i; /* j now holds the address of i */ -> wrong!
ip = &i; /* ip now holds the address of i */ -> correct!
```

Doing `*ip` means using the *indirection operator* `*` and so `*ip` is 
the indirection operator applied to `ip`.

The moral of the story here is that you do not use the indirection 
operator if you want to change where a pointer points at.

The other moral of the story is that the pointer type and the 
variable type it points to must match:

```c 
int i;
double d;
int *ip = &i; /* this is correct, int to int */ 
ip = &d; /* this is wrong, int to double */
```

### Address of Data
The most basic way to make a pointer is with the "address-of" operator '&'.

For example:

```c
  int i
  double a[5];

  int *p = &i;
  double *q = &a[3];

  printf("%p\n", (void *)p);
  printf("%p\n", (void *)q);
```

Now `&i` gives the address-of variable `i`, which points to i's location.
Similarly, `&a[3]` prints the address-of element 3 of a, so the fourth
element of the array.
The address-of operator & gives you the location where something is stored,
not the value inside it. So you can only use it on things that have a location,
such as variables and array elements, not on plain values like 5 or i + 1.
The one common exception is a bit field, which is too small to have its own address.


### Pointer Types
For each data type `t`, there is a type of pointers to type `t`;
In other words, if `x` is int, `&x` is `int *` ("pointer to int"), not `int`.
It holds the location of x, not an integer.

For these variables:

```c
  int i
  double a[5];
```

- `i` has type `int`, so we say `&i` is a "pointer to `int`"
- `a` has type `double[5]`, so we say "is a pointer to an array of five doubles"
- `a[3]` has type `double`, so we say `&a[3]` is a "pointer to `double`"


### Pointers to Unions
You can create pointers to a union type.

#### Union types 
A union is a custom data type used for storing several variables in the 
same memory space.
