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

    def adjust(i: int, length: int) -> None:
        nonlocal cmp_cnt
        temp = a[i]
        j = 2 * i + 1
        while j < length:
            if j + 1 < length:
                cmp_cnt += 1
                if a[j] < a[j + 1]:
                    j += 1
            cmp_cnt += 1
            if temp < a[j]:
                a[(j - 1) // 2] = a[j]
                j = 2 * j + 1
            else:
                break
        a[(j - 1) // 2] = temp

    build_turn = 0
    for i in range(n // 2 - 1, -1, -1):
        adjust(i, n)
        build_turn += 1
        print(f"Build #{build_turn}: {a}")

    pop_turn = 0
    for i in range(n - 1, 0, -1):
        a[i], a[0] = a[0], a[i]
        pop_turn += 1
        print(f"Pop #{pop_turn}: {a}")
        adjust(0, i)

    print(f"Total comparisons: {cmp_cnt}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="heap_sort.py",
        description="Demonstrate heap sort",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.parse_args()

    main()
