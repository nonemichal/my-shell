#include "string_view.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define BUILTINS_IMPLEMENTATION
#include "builtins.h"

#define PROMPT_START "$"
#define INPUT_BUFFER_LEN 1024

static char input_buffer[INPUT_BUFFER_LEN] = {0};
static bool running = true;

void execute_prompt(string_view_array prompt) {
  string_view command = sv_array_at(prompt, 0);
  if (sv_equal_str(command, builtin_names[BUILTIN_EXIT])) {
    running = false;
    return;
  } else if (sv_equal_str(command, builtin_names[BUILTIN_ECHO])) {
    printf("%s", command.data + 5); // echo offset
    return;
  } else if (sv_equal_str(command, builtin_names[BUILTIN_TYPE])) {
    if (prompt.len > 2) {
      printf("too many arguments\n");
      return;
    }

    string_view argument = sv_array_at(prompt, 1);
    for (size_t i = 0; i < BUILTIN_COUNT; i++) {
      if (sv_equal_str(argument, builtin_names[i])) {
        printf(SV_FMT " is a shell builtin\n", SV_ARG(argument));
        return;
      }
    }
    printf(SV_FMT ": not found\n", SV_ARG(argument));
    return;
  }

  printf(SV_FMT ": command not found\n", SV_ARG(command));
}

void shell_loop() {
  while (running) {
    printf(PROMPT_START);

    char const *const line = fgets(input_buffer, INPUT_BUFFER_LEN, stdin);
    if (line == nullptr) {
      printf("Error reading line\n");
      exit(EXIT_FAILURE);
    }

    string_view sv_line = sv_from_string(input_buffer);
    string_view_array sv_tokens = sv_split_by(sv_line, ' ');

    execute_prompt(sv_tokens);
  }
}

int main(int argc, char **argv) {
  shell_loop();
  return 0;
}
