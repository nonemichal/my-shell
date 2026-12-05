#ifndef BUILTINS_H
#define BUILTINS_H

#include <stdbool.h>
#include <stddef.h>

#define BUILTIN_LIST(X)                                                        \
  X(EXIT, "exit")                                                              \
  X(ECHO, "echo")                                                              \
  X(TYPE, "type")

typedef enum {
#define X(id, name) BUILTIN_##id,
  BUILTIN_LIST(X)
#undef X
      BUILTIN_COUNT
} builtin_id;

extern const char *const builtin_names[BUILTIN_COUNT];

#ifdef BUILTINS_IMPLEMENTATION
const char *const builtin_names[BUILTIN_COUNT] = {
#define X(id, name) [BUILTIN_##id] = name,
    BUILTIN_LIST(X)
#undef X
};
#endif

#endif // BUILTINS_H
