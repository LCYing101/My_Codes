#!/usr/bin/env python3
from __future__ import annotations

import argparse
from dataclasses import dataclass
import heapq
import textwrap


GUIDANCE = """
input format:
  The script reads from stdin in the following format:
    <w_1> <w_2> ... <w_n>
  where `n` is the number of leaf weights and each weight must be an integer.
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

    def weighted_path_length(self, depth: int = 0) -> int:
        if self.left is None and self.right is None:
            return self.value * depth

        total = 0
        if self.left is not None:
            total += self.left.weighted_path_length(depth + 1)
        if self.right is not None:
            total += self.right.weighted_path_length(depth + 1)
        return total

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


def build_huffman_tree(weights: list[int]) -> TreeNode | None:
    if not weights:
        return None

    heap: list[tuple[int, int, TreeNode]] = []
    for order, weight in enumerate(weights):
        heapq.heappush(heap, (weight, order, TreeNode(weight)))

    next_order = len(weights)
    while len(heap) > 1:
        left_weight, _, left = heapq.heappop(heap)
        right_weight, _, right = heapq.heappop(heap)
        parent = TreeNode(left_weight + right_weight, left, right)
        heapq.heappush(heap, (parent.value, next_order, parent))
        next_order += 1

    return heap[0][2]


def main() -> None:
    weights = list(map(int, input().split()))
    root = build_huffman_tree(weights)
    if root is not None:
        print(root.render_tree())
        weighted_path_length = root.weighted_path_length()
    else:
        weighted_path_length = 0
    print(f"Weighted path length: {weighted_path_length}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="huffman_tree.py",
        description="Demonstrate Huffman tree construction",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.parse_args()

    main()
