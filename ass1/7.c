#include <stdio.h>
#include <string.h>

int main(void) {
  char line[4096];

  while (fgets(line, (int)sizeof(line), stdin) != NULL) {
    size_t len = strlen(line);

    /* keep newline if present, but trim blanks/tabs before it */
    int has_newline = (len > 0 && line[len - 1] == '\n');
    size_t end = has_newline ? len - 1 : len;

    while (end > 0 && (line[end - 1] == ' ' || line[end - 1] == '\t')) end--;

    if (end == 0) {
      /* blank line (or only blanks/tabs) -> delete entirely */
      continue;
    }

    if (has_newline) {
      line[end] = '\n';
      line[end + 1] = '\0';
    } else {
      line[end] = '\0';
    }

    fputs(line, stdout);
  }

  return 0;
}

