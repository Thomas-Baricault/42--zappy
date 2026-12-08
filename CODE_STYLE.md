# Code style

This guide applies to the server, client, graphics client, and shared code. It can be
extended as the project develops.

## Formatting

Use the repository `.clang-format` configuration for C++ formatting. Run `make format` to
format C++ files, and `make format-check` to check them before submitting changes. The
formatter script restores the required space in access labels after clang-format runs.
VS Code's formatter may remove that space on save, so run `make format` afterward.
Keep at least two spaces before trailing comments. Access-section members are indented one
level farther than their access labels. Members of nested structures are indented one level
farther than their declarations. Line breaks in conditions are chosen by the author; the
formatter preserves manually wrapped conditions instead of imposing a column limit.

Keep two blank lines between the final `#include` and the first declaration or definition.
After `#pragma once`, put one blank line before the includes. Put C++ standard-library
includes first, then one blank line, then project includes. Keep include groups in that order.

## Naming

- Types and classes use `PascalCase`.
- Functions use `PascalCase`, except the required C++ entry point `main`.
- Local variables declared in function bodies use a `v` prefix, for example `vClient`.
- Class data members use the `m` prefix, for example `mTeam`.
- Function parameters use the `a` prefix, for example `aTeam`.
- Constants follow the existing `PascalCase` convention.

The prefixes distinguish local variables, members, and arguments; they do not encode types.

## C++ layout

- Put control-statement opening braces on the next line.
- Omit braces when a control statement has exactly one instruction.
- Separate function definitions by one blank line. Leave two blank lines between the
  constructor/destructor group and the other functions.
- Put spaces around standalone colons where clang-format supports it. Keep `::` together.
  Write access labels as `private :`, `protected :`, and `public :`.
- Order class access sections as private, protected, then public. Omit empty sections.
- Put pointer and reference symbols beside the variable name, for example `Type *aValue`
  and `Type &aValue`.
- Do not add copy constructors without a real copy requirement. Resource-owning types must
  still prevent unsafe copying.

## C++ language

Use C++23 without compiler extensions. Do not declare namespaces; use `static` for file-local
helpers and constants.

## Design principles

- Prefer designs that follow the SOLID principles: give each component a clear responsibility,
  depend on stable abstractions where they provide value, and keep components focused and
  straightforward to test.
- Use design patterns when they make the intent or structure clearer and solve a real
  recurring problem. Do not introduce patterns, layers, or abstractions just to follow a
  catalog; prefer the simplest design that remains maintainable.

## File organization

Keep each `.hpp` beside its corresponding `.cpp`. Keep each module's `main.cpp` in its root,
and group other related files into feature directories such as `server/network/` or
`server/config/`. Do not create separate `src/` and `include/` trees.

## Comments

Write code comments in simple English. Add comments only when they clarify non-obvious intent
or behavior.
