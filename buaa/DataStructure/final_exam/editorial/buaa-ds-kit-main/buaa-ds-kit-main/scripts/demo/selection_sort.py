#!/usr/bin/env python3
import argparse
import textwrap

GUIDANCE = """
input format:
  The script reads from stdin in the following format:
    <a_1> <a_2> ... <a_n>
  where `n` is the length of the sequence and `a` is the sequence to be sorted,
  each element of which must be an integer.
"""


def tidy_text(text: str) -> str:
    return textwrap.dedent(text)


def main() -> None:
    a = list(map(int, input().split()))
    n = len(a)
    cmp_cnt = 0
    for i in range(n - 1):
        d = i
        for j in range(i + 1, n):
            cmp_cnt += 1
            if a[j] < a[d]:
                d = j
        if d != i:
            a[d], a[i] = a[i], a[d]
        print(f"Turn #{i + 1}: {a}")
    print(f"Total comparisons: {cmp_cnt}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="selection_sort.py",
        description="Demonstrate selection sort",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.parse_args()

    main()
