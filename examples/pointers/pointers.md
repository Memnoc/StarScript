## Pointers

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
