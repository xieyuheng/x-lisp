#pragma once

// Process-global stdout redirection stack.
//
// `stdout_push` redirects fd 1 to `filename` and saves the previous fd 1;
// `stdout_drop` restores it in LIFO order. Calls must be balanced.
//
// Backing state is created lazily and lives until process exit; there is no
// reset API. `stdout_push` makes stdout unbuffered for the rest of the process.
// Not thread-safe.
void stdout_push(const char *filename);
void stdout_drop(void);
