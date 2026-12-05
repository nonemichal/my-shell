#include "string_view.h"
#include <ctype.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

string_view sv_from_string(const char *string) {
  if (string == nullptr)
    return (string_view){};

  size_t len = strlen(string);
  // string len sanity check
  if (len > MAX_STRING_VIEW_LEN)
    return (string_view){};

  return (string_view){.data = string, .len = len};
}

void sv_print(string_view sv) { printf("%.*s\n", (int)sv.len, sv.data); }

char sv_at(string_view sv, size_t index) {
  if (sv.data == nullptr || index > sv.len - 1)
    return '\0';

  return *(sv.data + index);
}

bool sv_equal(string_view a, string_view b) {
  if (a.len != b.len)
    return false;
  if (a.len == 0)
    return true;
  if (a.data == nullptr || b.data == nullptr)
    return false;

  return memcmp(a.data, b.data, a.len) == 0;
}

bool sv_equal_str(string_view sv, const char *str) {
  if (str == nullptr)
    return false;
  if (strnlen(str, sv.len + 1) != sv.len)
    return false;
  if (sv.len == 0)
    return true;
  if (sv.data == nullptr)
    return false;

  return memcmp(sv.data, str, sv.len) == 0;
}

string_view sv_trim(string_view sv) {
  if (sv.data == nullptr || sv.len == 0)
    return (string_view){};

  const char *trim_data = sv.data;
  size_t trim_len = sv.len;

  while (isspace((unsigned char)*trim_data)) {
    trim_data++;
    trim_len--;

    if (trim_len <= 0) {
      return (string_view){};
    }
  }

  const char *end_data = trim_data + trim_len - 1;
  while (isspace((unsigned char)*end_data)) {
    end_data--;
    trim_len--;
  }

  return (string_view){.data = trim_data, .len = trim_len};
}

string_view sv_array_at(string_view_array sv_array, size_t index) {
  if (sv_array.sv_ptr == nullptr || index > sv_array.len - 1)
    return (string_view){.data = nullptr, .len = 0};

  return *(sv_array.sv_ptr + index);
}

string_view_array sv_split_by(string_view sv, char delim) {
  string_view_array out = {.sv_ptr = nullptr, .len = 0};

  if (sv.data == nullptr || sv.len == 0)
    return out;

  string_view sv_trimmed = sv_trim(sv);
  size_t cap = 0;
  size_t i = 0;

  while (i < sv_trimmed.len) {
    while (i < sv_trimmed.len && sv_at(sv_trimmed, i) == delim) {
      i++;
    }

    size_t start = i;
    while (i < sv_trimmed.len && sv_at(sv_trimmed, i) != delim) {
      i++;
    }

    if (i == start) {
      break;
    }

    if (out.len >= cap) {
      size_t new_cap = cap ? cap * 2 : INIT_ALLOC_VALUE;
      if (new_cap > MAX_ALLOC_VALUE) {
        free(out.sv_ptr);
        return (string_view_array){.sv_ptr = nullptr, .len = 0};
      }

      string_view *sv_array = realloc(out.sv_ptr, new_cap * sizeof(*sv_array));
      if (sv_array == nullptr) {
        free(out.sv_ptr);
        return (string_view_array){.sv_ptr = nullptr, .len = 0};
      }

      out.sv_ptr = sv_array;
      cap = new_cap;
    }

    out.sv_ptr[out.len++] =
        (string_view){.data = sv_trimmed.data + start, .len = i - start};
  }

  return out;
}
