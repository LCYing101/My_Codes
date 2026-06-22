# BUAA DS Kit Agent Guide

## Project Purpose

`buaa-ds-kit` is an exam-support repository for the BUAA Data Structure course.

At the current stage, the repository mainly contains:

1. Raw courseware in `ppt/`
2. Extracted Chinese Markdown notes in `docs/`
3. Header-only C exam templates in `include/dsx/`
4. API reference documents and tests for those templates

The current goal is not to build a generic CS knowledge base. The goal is to maintain compact, accurate, exam-oriented course notes and practical C templates derived from or aligned with the course topics.

## Directory Contract

- `ppt/`
  - Stores the original `.pptx` courseware
  - Filenames are the canonical chapter identifiers
  - Do not rename files casually

- `docs/`
  - Stores Markdown notes corresponding to the PPT files
  - Each document should mirror the filename in `ppt/`, with only the extension changed from `.pptx` to `.md`
  - These documents are distilled notes, not full slide transcriptions
  - `docs/dsx/` stores user-oriented Chinese API references for `include/dsx/*.h`
  - `docs/dsx/` documents should explain how to use APIs, parameters, return values, ownership rules, and examples; do not use them for design essays
  - Keep `docs/dsx/` aligned one-to-one with public DSX headers; do not keep documents for removed aggregate headers

- `scripts/`
  - Reserved for utility scripts such as PPT extraction, packaging, note generation, or demo scripts
  - `scripts/demo/` stores Python demonstration scripts for course algorithms
  - Existing demos currently include:
    - `insertion_sort.py`
    - `binary_insertion_sort.py`
    - `selection_sort.py`
    - `bubble_sort.py`
    - `shell_sort.py`
    - `quick_sort.py`
    - `merge_sort.py`
    - `heap_sort.py`
    - `bst.py`
    - `huffman_tree.py`
    - `heap.py`
    - `expression_tree.py`
    - `mst.py`
    - `dijkstra.py`

- `include/`
  - Stores header-only C implementations related to course topics
  - `include/dsx/` is the active DSX template library
  - Headers should be C99-compatible and usable by including the header directly
  - Keep public APIs beginner-friendly and exam-oriented
  - Keep private helper functions `static inline` and prefixed with `_`
  - Prefer explicit `DsxStatus` returns over exiting the program
  - Do not call `exit()` from library code
  - For owned dynamic structures, provide a matching `free` / `destroy` helper and document ownership
  - Prefer focused headers for focused data structures; avoid reintroducing umbrella headers such as the removed `lookup.h` unless explicitly requested
  - Current lookup-related DSX headers are split by structure: `hashmap.h` for HashMap / HashSet and `trie.h` for Trie
  - Current tree-related DSX headers are split by structure: `bst.h`, `avl.h`, `pqueue.h`, and `huffman.h`; do not reintroduce aggregate `tree.h` unless explicitly requested
  - `vector.h` provides macro-generated dynamic arrays; keep its optional lifecycle `ops(DsxVectorOp op, const Type* src, Type* dest)` API for element construction, assignment, movement, and destruction, and do not add equality/search helpers unless explicitly requested
  - For macro-generated containers, prefer a default form that uses standard C operators where practical, plus an optional comparator/equality argument in the same public macro when custom behavior is needed
  - Keep merged macro APIs merged in docs and tests; for example `DSX_DECLARE_HASHMAP(Prefix, KeyType, ValueType, hash)` and `DSX_DECLARE_HASHMAP(Prefix, KeyType, ValueType, hash, equal)` are one public macro family

- `tests/`
  - `tests/dsx/` stores separate C tests for each `include/dsx/*.h`
  - `tests/run_dsx_tests.sh` compiles and runs all DSX tests with:
    ```bash
    gcc -std=c99 -Wall -Wextra -Werror -pedantic -I"${PROJECT_DIR}/include/dsx"
    ```
  - Keep DSX tests separated by header, for example `test_hashmap.c` for `hashmap.h` and `test_trie.c` for `trie.h`; do not add tests for removed aggregate headers
  - When a macro supports both default and custom comparator/equality forms, tests should compile and exercise both forms
  - Run `tests/run_dsx_tests.sh` after changing `include/dsx/`, `docs/dsx/`, or `tests/dsx/`

- `.agents/AGENTS.md`
  - Stores project-specific instructions for agents working in this repository

## Core Working Principle

When editing this repository, optimize for:

- faithfulness to the original PPT
- high signal density
- consistency across documents
- exam usefulness
- beginner-friendly C API usage for files under `docs/dsx/`

Do not optimize for:

- tutorial-style friendliness
- blog-style completeness
- broad external enrichment

Exception:

- `docs/dsx/` is intentionally beginner-oriented. It should be tidy, detailed, and user-facing, but still focused on API reference and examples rather than broad tutorials.

## Content Extraction Rules

When generating or revising files under `docs/`, use the original PPT as the primary source of truth.

### Keep

- concept definitions
- precise algorithm descriptions
- exact code snippets shown in the courseware
- important theorems, properties, equations, and relationships
- complexity conclusions
- explicit applicability conditions of data structures or algorithms

### Compress

- repetitive explanation
- long motivational setup
- classroom-style guiding questions
- narrative examples that do not carry exam-relevant knowledge

### Usually Omit

- promotional language
- emotional language
- generic teaching filler
- external knowledge not supported by the PPT

Exception:

- keep an "extended" structure if the PPT clearly treats it as important, such as `Trie`, `B-Tree`, `B+Tree`, or `Hash`

## Source-of-Truth Rule

If a `docs/*.md` file conflicts with the original PPT:

- trust the PPT
- update the Markdown to match the PPT

Do not silently replace courseware content with a more modern, cleaner, or personally preferred variant unless the user explicitly asks for that.

The same rule applies to demonstration scripts under `scripts/demo/`:

- trust the PPT and matching `docs/*.md` algorithm first
- keep the algorithm structure and observation points consistent with the courseware
- do not swap in a more common textbook variant just because it is easier to implement

## Language Rule

- Markdown documents under `docs/` should be written in Chinese
- `AGENTS.md` and repository-level meta-instructions may be written in English
- Common technical terms may keep their English forms, for example `Trie`, `BST`, `Hash`, `B-Tree`
- `docs/dsx/` should also be written in Chinese and should use clear API-reference wording for beginners

## Markdown Style Rules

### Document Structure

Prefer this structure when applicable:

1. definition
2. key properties or conclusions
3. algorithms
4. complexity or applicability
5. chapter takeaways

Use heading depth consistently:

- `#` for chapter title
- `##` for major topic blocks
- `###` for focused subsections

### Formula Style

- Use inline math only when the expression is embedded inside a sentence
- Use display math for standalone formulas:

```md
$$
...
$$
```

- Do not use backticks for mathematical formulas

### Code Block Style

- Use fenced code blocks with the `c` info string for C or pseudo-C code
- Keep code examples readable and consistent across all documents

Control statement rules:

- A short body may stay on the same line as the control statement, for example:
  - `if (...) statement;`
  - `else statement;`
  - `for (...) statement;`
  - `while (...) statement;`
- If the body is wrapped onto the next line, braces are required
- Never place two control statements on the same line
  - forbidden: `if (...) ...; else ...;`
  - forbidden: `for (...) if (...) ...;`
  - forbidden: `while (...) if (...) ...;`
- For empty-loop patterns such as `while (...);`, keep the semicolon on the same line

## Update Policy

When revising existing notes:

- prefer targeted edits over large rewrites
- if you are only fixing formula style or code-block style, do not rewrite the surrounding prose
- if you add a new concept section, verify that it is actually supported by the matching PPT

When revising existing demo scripts:

- preserve the algorithm variant currently required by the PPT or notes
- if a progress line is labeled `Turn #...`, make sure it matches the PPT notion of `第 i 趟`
- if the PPT does not define `趟` clearly for that algorithm, prefer a more precise label such as `Partition #...`, `Build #...`, or `Pop #...`
- do not change an algorithm from top-down to bottom-up, or vice versa, unless the user explicitly asks for that PPT variant
- keep each demo script runnable on its own; do not introduce a shared helper module for tree rendering or node definitions unless the user explicitly asks for that refactor
- use standard `input()` and `print()` in demo scripts unless the user explicitly asks for another I/O style
- for expression demos, treat both integers and identifiers as valid atomic operands, and keep infix / prefix / suffix terminology consistent with the course notes
- for graph demos, do not silently change whether input edges are interpreted as directed or undirected; if directionality is configurable, keep the CLI option and its default behavior explicit in both code and help text
- for shortest-path demos, keep the path printout and path-length output easy to read from the terminal; do not replace the textual path form with a data-only dump unless the user explicitly asks for that

When revising `include/dsx/` headers:

- preserve C99 compatibility
- keep headers self-contained except for intentional includes of other DSX headers such as `common.h`
- keep public names stable unless the user explicitly asks for an API redesign
- if a header is split, remove the obsolete aggregate header, document, and test instead of keeping compatibility wrappers unless the user asks for compatibility
- when adding optional macro arguments, use C99-clean dispatch that still passes `-Wpedantic`; avoid empty variadic macro calls
- update the matching `docs/dsx/*.md` reference when public APIs change
- update or add a matching `tests/dsx/test_*.c`
- run `tests/run_dsx_tests.sh`
- prefer straightforward implementations over clever abstractions
- use `int` for sizes and indexes unless an existing API already says otherwise
- use `DsxStatus` for recoverable errors where practical

When revising `docs/dsx/` API references:

- write for beginner users of the API
- use the standard structure:
  1. `# \`dsx/header.h\``
  2. `## 总览`
  3. `## API 参考`
  4. `## 示例`
- in `总览`, include the header purpose and a table covering public structs, functions, macros, and macro-generated APIs
- in `API 参考`, document each public macro, struct, enum, callback type, function, and macro-generated function family with signatures where practical
- include signatures, parameters, return values, ownership/lifetime notes, and short examples
- avoid design rationale, broad theory, or implementation history
- keep examples consistent with the current tests where possible

## Non-Goals

This repository is currently not trying to be:

- a full textbook rewrite
- a runnable software project
- a production-grade general-purpose algorithm library
- a broad computer science handbook

## Good Edits

- adding `Trie`, `B-Tree`, and `Hash` details to `docs/6_查找.md` based on `ppt/6_查找.pptx`
- converting standalone formulas into display math
- standardizing C code-block formatting across documents
- correcting a complexity statement to match the PPT
- adding or refining `include/dsx/` templates with matching Chinese API docs and tests
- improving `docs/dsx/` examples to make API usage clearer for beginners

## Bad Edits

- rewriting notes into interview-prep content
- replacing course algorithms with a different implementation just because it is more familiar
- renaming files in `ppt/` or `docs/` and breaking the one-to-one mapping
- adding external textbook material without user approval
- changing a DSX public API without updating `docs/dsx/` and `tests/dsx/`
- adding DSX code that requires a non-C99 compiler without explicit approval
