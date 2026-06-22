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
    for i in range(1, n):
        temp = a[i]
        low = 0
        high = i - 1
        while low <= high:
            mid = (low + high) // 2
            cmp_cnt += 1
            if temp < a[mid]:
                high = mid - 1
            else:
                low = mid + 1
        for j in range(i - 1, low - 1, -1):
            a[j + 1] = a[j]
        a[low] = temp
        print(f"Turn #{i}: {a}")
    print(f"Total comparisons: {cmp_cnt}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="binary_insertion_sort.py",
        description="Demonstrate binary insertion sort",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.parse_args()

    main()
