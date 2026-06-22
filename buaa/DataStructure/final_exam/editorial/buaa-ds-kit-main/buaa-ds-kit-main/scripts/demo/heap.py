#!/usr/bin/env python3
from __future__ import annotations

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

    @classmethod
    def from_heap_sequence(
        cls,
        values: list[int],
        index: int = 0,
    ) -> TreeNode | None:
        if index >= len(values):
            return None
        return cls(
            values[index],
            cls.from_heap_sequence(values, 2 * index + 1),
            cls.from_heap_sequence(values, 2 * index + 2),
        )

    @staticmethod
    def _clamp(value: int, low: int, high: int) -> int:
        return max(low, min(value, high))

    def _render_block(self) -> tuple[list[str], int, int]:
        horizontal_gap = 3
        branch_margin = 2

        label = str(self.value)
        label_width = len(label)
        label_center = label_width // 2

        if self.left is None and self.right is None:
            return [label], label_width, label_center

        if self.left is None:
            right_lines, right_width, right_center = self.right._render_block()
            right_x = label_width + horizontal_gap // 2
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
            root_x = left_width + horizontal_gap // 2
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

        left_x = 0
        right_x = left_width + horizontal_gap
        left_root = left_x + left_center
        right_root = right_x + right_center

        visual_right = max(left_x + left_width - 1, right_x + right_width - 1)
        ideal_root_center = visual_right // 2
        lower_bound = left_root + branch_margin
        upper_bound = right_root - branch_margin
        if lower_bound <= upper_bound:
            root_center = self._clamp(ideal_root_center, lower_bound, upper_bound)
        else:
            root_center = (left_root + right_root) // 2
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


def build_heap(values: list[int], is_min_heap: bool) -> list[int]:
    heap: list[int] = []
    for value in values:
        heap.append(value)
        _sift_up(heap, len(heap) - 1, is_min_heap)
    return heap


def _sift_up(heap: list[int], index: int, is_min_heap: bool) -> None:
    while index > 0:
        parent = (index - 1) // 2
        if _comes_before(heap[index], heap[parent], is_min_heap):
            heap[index], heap[parent] = heap[parent], heap[index]
            index = parent
        else:
            return


def _comes_before(left: int, right: int, is_min_heap: bool) -> bool:
    if is_min_heap:
        return left < right
    return left > right


def render_heap_state(heap: list[int]) -> str:
    parts = [f"Sequence form: {heap}"]
    root = TreeNode.from_heap_sequence(heap)
    if root is not None:
        parts.append("Tree form:")
        parts.append(root.render_tree().rstrip())
    return "\n".join(parts) + "\n"


def main(args: argparse.Namespace) -> None:
    values = [int(token) for token in input().split()]
    heap: list[int] = []
    for value in values:
        heap.append(value)
        _sift_up(heap, len(heap) - 1, args.min)
        if args.steps:
            print(f"After inserted {value}:")
            print(render_heap_state(heap))
    if not args.steps:
        print(render_heap_state(heap))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="heap.py",
        description="Demonstrate heap construction",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    heap_type_group = parser.add_mutually_exclusive_group()
    heap_type_group.add_argument(
        "--min",
        action="store_true",
        default=False,
        help="Construct a min heap instead of the default max heap",
    )
    heap_type_group.add_argument(
        "--max",
        action="store_true",
        default=False,
        help="Construct a max heap",
    )
    parser.add_argument(
        "--steps",
        action="store_true",
        default=False,
        help="Whether to print the heap structure step by step",
    )
    main(parser.parse_args())
