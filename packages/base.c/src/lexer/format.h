#pragma once

// Format `span` within `context` into `buffer`.
// Temporary data is released before returning.
void write_span_in_context(
  buffer_t *buffer,
  struct span_t span,
  const char *context
);

// Format an error message with source location into `buffer`.
// `location.pathname` is borrowed for the duration of this call.
void write_message_with_location(
  buffer_t *buffer,
  const char *message,
  struct source_location_t location
);
