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
    cmp_cnt = 0
    partition_cnt = 0

    def quick(left: int, right: int) -> None:
        nonlocal cmp_cnt, partition_cnt
        if left < right:
            i = left
            j = right + 1
            pivot = a[left]
            while True:
                while True:
                    i += 1
                    cmp_cnt += 1
                    if i == right or a[i] >= pivot:
                        break
                while True:
                    j -= 1
                    cmp_cnt += 1
                    if j == left or a[j] <= pivot:
                        break
                if i < j:
                    a[i], a[j] = a[j], a[i]
                else:
                    break
            a[left], a[j] = a[j], a[left]
            partition_cnt += 1
            print(f"Partition #{partition_cnt}: {a}")
            quick(left, j - 1)
            quick(j + 1, right)

    quick(0, len(a) - 1)
    print(f"Total comparisons: {cmp_cnt}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="quick_sort.py",
        description="Demonstrate quick sort",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.parse_args()

    main()
