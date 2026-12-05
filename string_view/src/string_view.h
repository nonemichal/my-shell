#ifndef STRING_VIEW_H
#define STRING_VIEW_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_VIEW_LEN 1024
#define INIT_ALLOC_VALUE 8
#define MAX_ALLOC_VALUE 1024

#define SV_FMT "%.*s"
#define SV_ARG(sv) (int)(sv).len, ((sv).data ? (sv).data : "")

typedef struct {
  const char *data;
  size_t len;
} string_view;

typedef struct {
  string_view *sv_ptr;
  size_t len;
} string_view_array;

string_view sv_from_string(const char *string);
void sv_print(string_view sv);
char sv_at(string_view sv, size_t index);
bool sv_equal(string_view sv1, string_view sv2);
bool sv_equal_str(string_view sv, const char *str);
string_view sv_trim(string_view sv);

string_view sv_array_at(string_view_array sv_array, size_t index);
string_view_array sv_split_by(string_view sv, char delim);

#endif // STRING_VIEW_H
