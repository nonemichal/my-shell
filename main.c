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

void execute_command(string_view_array prompt) {
  string_view command = sv_array_at(prompt, 0);
  if (sv_equal_str(command, builtin_names[BUILTIN_EXIT])) {
    running = false;
    return;
  } else if (sv_equal_str(command, builtin_names[BUILTIN_ECHO])) {
    printf("%s", input_buffer + 5);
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

    execute_command(sv_tokens);
  }
}

int main(int argc, char **argv) {
  shell_loop();
  return 0;
}
