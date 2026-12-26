# C coding style

Use a readable, vertically structured C style.

Indentation uses four spaces. Tabs are not used.

Opening braces are placed on the same line as the declaration or statement that introduces the block. Closing braces are placed on their own line.

Each statement occupies its own line. Do not compress functions, conditionals, or multiple operations onto one line.

Use spaces after commas and around binary operators. Separate logical sections with blank lines.

Use `snake_case` for functions and variables, `UPPER_SNAKE_CASE` for macros and enum constants, and `PascalCase` for typedef names.

New C header files use `#pragma once` as their include guard. Do not add a separate `#ifndef`/`#define`/`#endif` guard to a new header. Existing headers may retain their current guards unless they are otherwise being revised.

File-local variables and functions use `static`. Keep related file-local state grouped near the top of the file.

Place declarations before the main operations of a function. Use vertically formatted compound literals and designated initializers when they contain multiple fields.

Use explicit floating-point suffixes such as `0.1f`.

Include the corresponding local header first when one exists, followed by project headers and then library headers when practical. Keep include ordering consistent within the file.

When a rule is ambiguous, match the formatting of `examples/hello-world`.
