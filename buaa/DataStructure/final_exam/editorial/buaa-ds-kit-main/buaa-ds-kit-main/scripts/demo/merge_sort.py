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
    tmp = [0] * n

    def merge(left: int, leftend: int, rightend: int) -> None:
        nonlocal cmp_cnt
        i = left
        j = leftend + 1
        q = left
        while i <= leftend and j <= rightend:
            cmp_cnt += 1
            if a[i] <= a[j]:
                tmp[q] = a[i]
                i += 1
            else:
                tmp[q] = a[j]
                j += 1
            q += 1
        while i <= leftend:
            tmp[q] = a[i]
            q += 1
            i += 1
        while j <= rightend:
            tmp[q] = a[j]
            q += 1
            j += 1
        for idx in range(left, rightend + 1):
            a[idx] = tmp[idx]

    turn = 0
    step = 1
    while step < n:
        left = 0
        while left + step < n:
            leftend = left + step - 1
            rightend = min(left + step * 2 - 1, n - 1)
            merge(left, leftend, rightend)
            left += step * 2
        turn += 1
        print(f"Turn #{turn}: {a}")
        step *= 2
    print(f"Total comparisons: {cmp_cnt}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="merge_sort.py",
        description="Demonstrate merge sort",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.parse_args()

    main()
