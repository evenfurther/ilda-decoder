#include "ilda-decoder.h"
#include <stdio.h>
#include <string.h>

static ssize_t read_header(void *opaque, void *buffer, size_t len) {
  memcpy(buffer, opaque, len);
  return len;
}

int main(void) {
  const struct {
    uint8_t format, records, total_frames;
    bool accepted;
  } cases[] = {
      {2, 2, 0, true},
      {2, 2, 1, false},
      {1, 1, 0, false},
  };

  int failed = 0;
  for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
    uint8_t header[32] = {
        'I',
        'L',
        'D',
        'A',
        [7] = cases[i].format,
        [25] = cases[i].records,
        [29] = cases[i].total_frames,
    };
    ilda_state_t state;
    ilda_init(&state, read_header, header, true);
    bool accepted = ilda_read_next_header(&state) != NULL;
    if (accepted != cases[i].accepted) {
      fprintf(stderr, "Format %u, total frames %u: expected %s, got %s\n",
              (unsigned)cases[i].format, (unsigned)cases[i].total_frames,
              cases[i].accepted ? "acceptance" : "rejection",
              accepted ? "acceptance" : state.error);
      failed = 1;
    }
  }
  return failed;
}
