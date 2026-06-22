#!/usr/bin/env python3
from __future__ import annotations
from operator import mul

import argparse
from dataclasses import dataclass
import textwrap


GUIDANCE = """
input format:
  The script reads from stdin in the following format:
    <a_1> <a_2> ... <a_n>
  where `n` is the number of inserted elements and each element must be an integer.
"""


def tidy_text(text: str) -> str:
    return textwrap.dedent(text)


@dataclass(slots=True)
class TreeNode:
    value: int
    left: TreeNode | None = None
    right: TreeNode | None = None

    def render_tree(self) -> str:
        lines, _, _ = self._render_block()
        return "\n".join(line.rstrip() for line in lines) + "\n"

    @staticmethod
    def _clamp(value: int, low: int, high: int) -> int:
        return max(low, min(value, high))

    def _render_block(self) -> tuple[list[str], int, int]:
        HORIZONTAL_GAP = 3
        BRANCH_MARGIN = 2

        label = str(self.value)
        label_width = len(label)
        label_center = label_width // 2

        if self.left is None and self.right is None:
            return [label], label_width, label_center

        if self.left is None:
            right_lines, right_width, right_center = self.right._render_block()
            right_x = label_width + HORIZONTAL_GAP // 2
            right_root = right_x + right_center
            width = max(label_width, right_x + right_width)

            line0 = [" "] * width
            line1 = [" "] * width
            self._put_text(line0, 0, label)
            line1[label_center] = "└"
            for idx in range(label_center + 1, right_root):
                line1[idx] = "─"
            line1[right_root] = "┐"

            child_lines = self._place_child_lines(right_lines, right_x, width)
            return ["".join(line0), "".join(line1), *child_lines], width, label_center

        if self.right is None:
            left_lines, left_width, left_center = self.left._render_block()
            root_x = left_width + HORIZONTAL_GAP // 2
            root_center = root_x + label_center
            width = root_x + label_width

            line0 = [" "] * width
            line1 = [" "] * width
            self._put_text(line0, root_x, label)
            line1[left_center] = "┌"
            for idx in range(left_center + 1, root_center):
                line1[idx] = "─"
            line1[root_center] = "┘"

            child_lines = self._place_child_lines(left_lines, 0, width)
            return ["".join(line0), "".join(line1), *child_lines], width, root_center

        left_lines, left_width, left_center = self.left._render_block()
        right_lines, right_width, right_center = self.right._render_block()

        gap = HORIZONTAL_GAP
        left_x = 0
        right_x = left_width + gap
        left_root = left_x + left_center
        right_root = right_x + right_center

        visual_left = min(left_x, right_x)
        visual_right = max(left_x + left_width - 1, right_x + right_width - 1)
        ideal_root_center = (visual_left + visual_right) // 2

        lower_bound = left_root + BRANCH_MARGIN
        upper_bound = right_root - BRANCH_MARGIN

        root_center = (
            self._clamp(
                ideal_root_center,
                lower_bound,
                upper_bound,
            )
            if lower_bound <= upper_bound
            else (left_root + right_root) // 2
        )
        root_x = root_center - label_center

        min_x = min(0, root_x)
        max_x = max(root_x + label_width, right_x + right_width)
        width = max_x - min_x

        line0 = [" "] * width
        line1 = [" "] * width
        self._put_text(line0, root_x - min_x, label)

        left_root -= min_x
        root_center -= min_x
        right_root -= min_x
        left_x -= min_x
        right_x -= min_x

        line1[left_root] = "┌"
        for idx in range(left_root + 1, root_center):
            line1[idx] = "─"
        line1[root_center] = "┴"
        for idx in range(root_center + 1, right_root):
            line1[idx] = "─"
        line1[right_root] = "┐"

        child_height = max(len(left_lines), len(right_lines))
        child_lines: list[str] = []
        for idx in range(child_height):
            row = [" "] * width
            if idx < len(left_lines):
                self._put_text(row, left_x, left_lines[idx])
            if idx < len(right_lines):
                self._put_text(row, right_x, right_lines[idx])
            child_lines.append("".join(row))
        return ["".join(line0), "".join(line1), *child_lines], width, root_center

    @staticmethod
    def _place_child_lines(lines: list[str], offset: int, width: int) -> list[str]:
        placed: list[str] = []
        for line in lines:
            row = [" "] * width
            TreeNode._put_text(row, offset, line)
            placed.append("".join(row))
        return placed

    @staticmethod
    def _put_text(row: list[str], start: int, text: str) -> None:
        for idx, char in enumerate(text):
            row[start + idx] = char


def _insert_bst(node: TreeNode | None, value: int, multi: bool) -> tuple[TreeNode, int]:
    if node is None:
        return TreeNode(value), 0
    val = 0
    if value < node.value:
        node.left, val = _insert_bst(node.left, value, multi)
    elif value > node.value or multi:
        node.right, val = _insert_bst(node.right, value, multi)
    return node, val + 1


def main(args) -> None:
    values = list(map(int, input().split()))
    root = None
    tot_cmp = 0
    for value in values:
        root, new_cmp = _insert_bst(root, value, args.multi)
        tot_cmp += new_cmp
        if args.steps:
            print(f"After inserted {value}, total comparisons = {tot_cmp}:\n")
            print(root.render_tree())

    if not args.steps and root is not None:
        print(f"Total comparisons = {tot_cmp}\n")
        print(root.render_tree())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="binary_search_tree.py",
        description="Demonstrate binary search tree construction",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument(
        "--steps",
        action="store_true",
        default=False,
        help="Whether to print the tree structure step by step",
    )
    parser.add_argument(
        "--multi",
        action="store_true",
        default=False,
        help="Whether to allow multiple nodes with same values in the tree",
    )

    main(parser.parse_args())
