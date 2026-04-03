# Zig style C

# 1. Explicit Allocators Everywhere

One of Zig’s biggest ideas: **no hidden allocation**. Every function that allocates receives an allocator.

### Zig

```zig
fn createUser(allocator: Allocator, name: []const u8) !User {
    var user = try allocator.create(User);
    user.name = try allocator.dupe(u8, name);
    return user;
}
```

### Zig-style C

You define an allocator interface and pass it around.

```c
typedef struct Allocator {
    void* (*alloc)(size_t);
    void  (*free)(void*);
} Allocator;

User* user_create(Allocator* a, const char* name) {
    User* user = a->alloc(sizeof(User));
    if (!user) return NULL;

    user->name = strdup(name); // or allocator version
    return user;
}
```

Better yet, implement **arena / temp allocators** like Zig:

```c
typedef struct {
    uint8_t* memory;
    size_t capacity;
    size_t offset;
} Arena;
```

Then pass it everywhere.

### Rule

In Zig-style C:

* **No direct `malloc`**
* **Every allocation uses a passed allocator**

---

# 2. Error Handling Without Exceptions

Zig uses `!T`.

C equivalent: **explicit error codes + out parameters**.

### Zig

```zig
fn readFile(allocator: Allocator, path: []const u8) ![]u8
```

### Zig-style C

```c
typedef enum {
    ERR_OK = 0,
    ERR_IO,
    ERR_OOM
} Error;

Error read_file(Allocator* a, const char* path, Buffer* out);
```

Usage:

```c
Buffer buf;

Error err = read_file(&alloc, "data.txt", &buf);
if (err) {
    printf("error: %d\n", err);
    return err;
}
```

### Optional improvement

Use **result structs**:

```c
typedef struct {
    Error err;
    Buffer value;
} Result_Buffer;
```

This mirrors Zig’s error unions more closely.

---

# 3. `defer` Style Cleanup

Zig:

```zig
defer allocator.free(buf);
```

In C you simulate this with **cleanup labels**.

```c
Error process() {
    char* buf = NULL;

    buf = malloc(1024);
    if (!buf) return ERR_OOM;

    if (something_failed())
        goto cleanup;

cleanup:
    free(buf);
    return ERR_OK;
}
```

Many Zig-style C programmers prefer:

```c
#define defer(start, end) for (int _i = ((start), 0); !_i; ((end), ++_i))
```

Example:

```c
defer(FILE* f = fopen("file.txt","r"), fclose(f)) {
    // body
}
```

But **labels are the most robust**.

---

# 4. No Hidden Control Flow

Zig avoids magical behavior.

In C:

Avoid:

* macros with side effects
* global state
* implicit ownership

Prefer:

```c
Buffer buffer_init(Allocator* a, size_t cap);
void buffer_deinit(Allocator* a, Buffer* b);
```

---

# 5. Struct-Oriented Design (Not OOP)

Zig uses **data + functions**, not classes.

So write C like:

```c
typedef struct {
    char* data;
    size_t len;
    size_t cap;
} String;
```

Functions:

```c
Error string_append(Allocator* a, String* s, const char* text);
void string_free(Allocator* a, String* s);
```

NOT:

```c
String* string_new();
```

Prefer **value structs**.

---

# 6. Slice Style APIs

Zig uses slices:

```zig
[]u8
```

You can replicate with:

```c
typedef struct {
    uint8_t* data;
    size_t len;
} Slice;
```

Example:

```c
Slice read_file(...);
```

This is **very Zig-like**.

---

# 7. Avoid Header/Source Hell

Zig doesn't separate headers.

In C you can approximate by:

* **single-header libraries**
* or **static inline functions**

Example:

```c
#ifndef BUFFER_H
#define BUFFER_H
...
#endif
```

Or use:

```
buffer.c
buffer.h
```

But keep APIs **minimal and explicit**.

---

# 8. Debug Assertions Everywhere

Zig uses:

```zig
std.debug.assert()
```

C equivalent:

```c
#include <assert.h>

assert(ptr != NULL);
```

For Zig style:

```c
#define ASSERT(x) do { if(!(x)) abort(); } while(0)
```

---

# 9. Compile-Time Safety Mindset

Zig encourages compile-time thinking.

In C:

Use:

```c
_Static_assert(sizeof(int) == 4, "unexpected int size");
```

And constants:

```c
enum { MAX_BUFFER = 4096 };
```

Instead of macros.

---

# 10. Minimal Dependencies

Zig philosophy:

* prefer **simple code over libraries**

In Zig-style C:

Prefer writing small utilities yourself:

* dynamic array
* string builder
* arena allocator
* hash map

This gives **full control**, like Zig.

---

# 11. Ownership Rules (Very Important)

This is where Zig shines.

Document ownership like:

```c
// Caller owns returned buffer
Buffer read_file(Allocator* a, const char* path);

// Does NOT take ownership
Error parse_json(Slice input, Json* out);
```

Every function should clearly state:

* **who allocates**
* **who frees**

---

# 12. Build System Philosophy

Zig has a great build system.

In C emulate minimalism:

Use **one simple build command**:

```bash
cc -Wall -Wextra -Werror -std=c11 main.c
```

Or a tiny Makefile.

Avoid huge build frameworks unless necessary.

---

# A Very Zig-Style C Example

```c
Error file_read_all(
    Allocator* a,
    const char* path,
    Slice* out
) {
    Error err = ERR_OK;
    FILE* f = NULL;
    uint8_t* data = NULL;

    f = fopen(path, "rb");
    if (!f) return ERR_IO;

    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    rewind(f);

    data = a->alloc(size);
    if (!data) {
        err = ERR_OOM;
        goto cleanup;
    }

    fread(data, 1, size, f);

    out->data = data;
    out->len = size;

cleanup:
    if (f) fclose(f);
    return err;
}
```

This mirrors Zig design surprisingly well.

---

# The Real Zig Philosophy You Should Bring to C

More than syntax, it's about **discipline**:

1. **Explicit memory**
2. **Explicit errors**
3. **Explicit ownership**
4. **No hidden control flow**
5. **Small composable utilities**
6. **Predictable APIs**

---

💡 **My suggestion for you**

If you're serious about Zig-style C, build these first:

1. **Allocator interface**
2. **Arena allocator**
3. **Slice type**
4. **Dynamic array**
5. **String builder**
6. **Error enum system**

That becomes your **mini Zig runtime for C**.

