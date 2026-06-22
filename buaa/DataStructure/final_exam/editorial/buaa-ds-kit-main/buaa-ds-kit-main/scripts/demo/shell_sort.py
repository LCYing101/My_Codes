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
    turn = 0
    gap = n
    while gap > 1:
        gap = gap // 2
        while True:
            flag = 0
            for i in range(n - gap):
                j = i + gap
                cmp_cnt += 1
                if a[i] > a[j]:
                    a[i], a[j] = a[j], a[i]
                    flag = 1
            if flag == 0:
                break
        turn += 1
        print(f"Turn #{turn}: {a}")
    print(f"Total comparisons: {cmp_cnt}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="shell_sort.py",
        description="Demonstrate shell sort",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.parse_args()

    main()
