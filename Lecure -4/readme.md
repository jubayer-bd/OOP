# OOP Midterm Cheat Sheet (CSE 1201)

---

## Lecture 1 — Introduction to OOP

**Object** = a unit that combines data + functions that operate on that data.
**Class** = blueprint for objects (e.g., class `Car`; objects `Toyota`, `BMW`).

**Characteristics of OOP**
- Programs divided into classes and functions
- Data is hidden, not accessible by external functions
- Inheritance → code reusability
- New data/functions added easily
- Data > functions in importance
- Data & function tied together in a class
- Objects communicate via messages (function calls)

**4 Pillars of OOP**
| Pillar | Idea |
|---|---|
| Encapsulation | Bundles data (attributes) + functions (behavior) into a class |
| Abstraction | Hides implementation detail, shows only essentials |
| Inheritance | Reuse code by deriving new classes from existing ones |
| Polymorphism | One interface, many forms (e.g., constructor overloading) |

**Data Hiding**: data concealed inside a class, made `private`, so outside functions can't access it directly. Mechanism = access modifiers.

**Access Modifiers**
| Modifier | Accessible from |
|---|---|
| `private` | only within the class (highest security) |
| `protected` | class + derived classes (medium security) |
| `public` | anywhere (no security) |

---

## Lecture 2 — User Defined Functions (C)

**Function** = group of statements performing a specific task.
**Types**: Library functions (`printf`, `scanf`) vs. User Defined Functions (UDF).

**Function definition needs:**
1. Function name
2. Function type (return type)
3. Parameter list
4. Local variable declarations
5. Function statements
6. Return statement

```c
function_type function_name(parameter list) {
   local variable declaration;
   executable statements;
   return statement;
}
```

**Function Prototype**: declares name/params/return type *without* a body — tells compiler the function will be defined/used later.

**4 Categories of UDF** (by argument & return presence):
| Category | Example use |
|---|---|
| No argument, no return | prints something fixed |
| Argument, no return | `void display(int x)` |
| Argument + return | `int sum(int a, int b)` |
| No argument, but return | `int getValue()` |

**Call by Value vs Call by Reference**
| | Call by Value | Call by Reference |
|---|---|---|
| Passes | a copy of the variable | the address (`&var`) |
| Original variable | unchanged after call | **changed** after call |
| Function signature | `void f(int a)` | `void f(int *a)` |

⚠️ This distinction reappears in Lec 4 — copy constructors **must** take a reference parameter, or you get infinite recursion.

**Recursion**: a function calls itself.
- Must have a **base case** (stops recursion)
- Must have a **recursive case** (calls itself on smaller input)
- Classic example: factorial `n * factorial(n-1)`, base case `n==0 → return 1`

---

## Lecture 3 — Structures

**Structure**: user-defined type grouping different data types into one unit (unlike arrays, which hold only one data type).

```c
struct student {
   char name[20];
   int age;
   int ID_Number;
   float CGPA;
};
```

**Elements of a struct definition**: keyword `struct` + tag name + terminating semicolon.

**Declaring variables**: `struct student student1, student2;` (or combined with the definition).

**Initialization rules**
- Can't initialize individual members *inside* the template
- Order of values in `{ }` must match order of members

**Accessing members**: dot operator `.`
```c
scanf("%s", student1.name);
printf("%d", student1.age);
```

**Array of structures**: `struct book b[100];` then loop with `b[i].name`, etc.

**Passing struct to function**: pass by value — `void display(struct Student s)`.

**typedef**: creates an alias for a struct type.
```c
typedef struct ComputerEngineeringStudent {
   int roll; float cgpa; char name[100];
} coe;
coe student1;   // no need to write "struct" every time
```

---

## Lecture 4 — Classes, Objects, Constructors, Destructors ⭐ (core topic)

**Object**: an instance of a class — memory is allocated when it's created.
```cpp
Customer c1, c2;   // like: int a;
```

**Class**: describes a *set* of objects — what data they hold + what operations they support.
```cpp
class ClassName {
   // data members (fields)
   // member functions (methods)
};
```
⚠️ You cannot assign values to fields inside the class definition itself — only after creating an object.

**Convention**: data members → `private`; methods → `public` (don't make fields public).

```cpp
class Box {
private:
    float height, width, depth;
public:
    void setValues(float h, float w, float d) { height=h; width=w; depth=d; }
    float calculateVolume() { return height * width * depth; }
};
```

### Constructor
- Special function, **same name as class**, runs automatically when object is created
- Used for initialization
- No return type (not even `void`)
- If you don't define one, C++ auto-generates a default constructor
- Declared `public`
- Cannot be inherited (but a derived class can call the base constructor)
- Can have default arguments
- Called exactly once per object, automatically

**Types of Constructor**
| Type | Signature | Purpose |
|---|---|---|
| Default | `Box()` | no parameters |
| Parameterized | `Box(float h, float w, float d)` | initializes with given values |
| Copy | `Box(const Box &old_obj)` | copies another object's data |

**Constructor Overloading**
- Same class can have 2+ constructors sharing the same name but different parameter lists (a form of **Polymorphism**)
- Compiler picks the right one based on type/number of arguments passed

**Constructor chaining (delegation)**
```cpp
Box() { cout << "Default constructor called"; }
Box(float h, float w, float d) : Box() {   // delegates to default first
   height=h; width=w; depth=d;
   cout << "Parameterized constructor called";
}
```

### `this` pointer
- Refers to the **current object** invoking the method
- Resolves naming collisions between parameters and member variables:
```cpp
Box(float height, float width, float depth) {
   this->height = height;   // this->height = member, height = parameter
}
```

### Copy Constructor
- Copies properties of one object into a new object
- **Default** version: compiler auto-copies all members
- **Customized** version — must take parameter **by reference**:
```cpp
Box(Box &orgObj) {         // NOT Box(Box orgObj) — would recurse infinitely!
   this->height = orgObj.height;
   this->width  = orgObj.width;
   this->depth  = orgObj.depth;
}
```
Usage: `Box mybox2(mybox1);` — calls copy constructor.

### Destructor
- Automatically called when object is destroyed
- Used to release resources (memory, files)
- **Opposite of constructor**

**Characteristics**
- Same name as class, prefixed with `~`
- No return type
- **No parameters** (cannot be overloaded)
- Only **one** destructor allowed per class

```cpp
class Student {
private:
    int* marks;
public:
    Student() { marks = new int; cout << "Memory Allocated"; }
    ~Student() { delete marks; cout << "Memory Released"; }
};
```

---

## High-Yield Exam Traps to Remember
1. Class fields can't be assigned values *in the definition* — only after object creation.
2. Copy constructor parameter **must be a reference** (`&`) — passing by value causes infinite recursion.
3. Destructors: no return type, no parameters, only one per class, name = `~ClassName`.
4. Constructor has **no return type at all** (not even `void`) — different from a normal function.
5. `private` = highest security, `public` = no security, `protected` = in between (accessible to derived classes).
6. Call by reference actually changes the caller's original variables; call by value does not.
7. Struct members and object members are both accessed with the dot `.` operator.