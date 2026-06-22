#!/usr/bin/env python3
from __future__ import annotations

import argparse
from dataclasses import dataclass
import textwrap


GUIDANCE = """
input format:
  The script reads from stdin in the following format:
    <expression>
  where operands may be integers or identifiers, and supported operators are
  +, -, *, /, ^, together with parentheses. The default input mode is infix;
  use command line options to read prefix or suffix expressions instead.
"""

OPERATORS = {"+", "-", "*", "/", "^"}
PRECEDENCE = {
    "+": 1,
    "-": 1,
    "*": 2,
    "/": 2,
    "^": 3,
}
RIGHT_ASSOCIATIVE = {"^"}


def tidy_text(text: str) -> str:
    return textwrap.dedent(text)


@dataclass(slots=True)
class TreeNode:
    value: str
    left: TreeNode | None = None
    right: TreeNode | None = None

    def render_tree(self) -> str:
        lines, _, _ = self._render_block()
        return "\n".join(line.rstrip() for line in lines) + "\n"

    def prefix_expression(self) -> str:
        parts = [self.value]
        if self.left is not None:
            parts.append(self.left.prefix_expression())
        if self.right is not None:
            parts.append(self.right.prefix_expression())
        return " ".join(parts)

    def suffix_expression(self) -> str:
        parts: list[str] = []
        if self.left is not None:
            parts.append(self.left.suffix_expression())
        if self.right is not None:
            parts.append(self.right.suffix_expression())
        parts.append(self.value)
        return " ".join(parts)

    def infix_expression(self) -> str:
        return self._infix_expression(None, False)

    @staticmethod
    def _clamp(value: int, low: int, high: int) -> int:
        return max(low, min(value, high))

    def _render_block(self) -> tuple[list[str], int, int]:
        horizontal_gap = 3
        branch_margin = 2

        label = self.value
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

    def _infix_expression(
        self,
        parent_operator: str | None,
        is_right_child: bool,
    ) -> str:
        if self.value not in OPERATORS:
            return self.value

        left_expr = self.left._infix_expression(self.value, False)
        right_expr = self.right._infix_expression(self.value, True)
        expression = f"{left_expr} {self.value} {right_expr}"

        if parent_operator is None:
            return expression
        if PRECEDENCE[self.value] < PRECEDENCE[parent_operator]:
            return f"({expression})"
        if (
            PRECEDENCE[self.value] == PRECEDENCE[parent_operator]
            and is_right_child
            and self.value in {"-", "/"}
        ):
            return f"({expression})"
        return expression


def tokenize(expression: str) -> list[str]:
    tokens: list[str] = []
    idx = 0
    while idx < len(expression):
        char = expression[idx]
        if char.isspace():
            idx += 1
        elif char.isdigit():
            start = idx
            while idx < len(expression) and expression[idx].isdigit():
                idx += 1
            tokens.append(expression[start:idx])
        elif char.isalpha() or char == "_":
            start = idx
            while idx < len(expression) and (
                expression[idx].isalnum() or expression[idx] == "_"
            ):
                idx += 1
            tokens.append(expression[start:idx])
        elif char in OPERATORS or char in {"(", ")"}:
            tokens.append(char)
            idx += 1
        else:
            raise ValueError(f"Unsupported character: {char}")
    return tokens


def infix_to_postfix(tokens: list[str]) -> list[str]:
    output: list[str] = []
    operators: list[str] = []

    for token in tokens:
        if is_operand(token):
            output.append(token)
        elif token == "(":
            operators.append(token)
        elif token == ")":
            while operators and operators[-1] != "(":
                output.append(operators.pop())
            if not operators:
                raise ValueError("Mismatched parentheses")
            operators.pop()
        else:
            while operators and operators[-1] in OPERATORS:
                top = operators[-1]
                if PRECEDENCE[top] > PRECEDENCE[token] or (
                    PRECEDENCE[top] == PRECEDENCE[token]
                    and token not in RIGHT_ASSOCIATIVE
                ):
                    output.append(operators.pop())
                else:
                    break
            operators.append(token)

    while operators:
        top = operators.pop()
        if top in {"(", ")"}:
            raise ValueError("Mismatched parentheses")
        output.append(top)
    return output


def is_operand(token: str) -> bool:
    return token not in OPERATORS and token not in {"(", ")"}


def build_expression_tree(postfix_tokens: list[str]) -> TreeNode:
    stack: list[TreeNode] = []
    for token in postfix_tokens:
        if is_operand(token):
            stack.append(TreeNode(token))
        else:
            right = stack.pop()
            left = stack.pop()
            stack.append(TreeNode(token, left, right))
    if len(stack) != 1:
        raise ValueError("Invalid expression")
    return stack[0]


def build_expression_tree_from_prefix(prefix_tokens: list[str]) -> TreeNode:
    stack: list[TreeNode] = []
    for token in reversed(prefix_tokens):
        if is_operand(token):
            stack.append(TreeNode(token))
        else:
            left = stack.pop()
            right = stack.pop()
            stack.append(TreeNode(token, left, right))
    if len(stack) != 1:
        raise ValueError("Invalid expression")
    return stack[0]


def build_expression_tree_from_suffix(suffix_tokens: list[str]) -> TreeNode:
    return build_expression_tree(suffix_tokens)


def main(args: argparse.Namespace) -> None:
    expression = input().strip()
    tokens = tokenize(expression)
    if args.prefix:
        root = build_expression_tree_from_prefix(tokens)
    elif args.suffix:
        root = build_expression_tree_from_suffix(tokens)
    else:
        root = build_expression_tree(infix_to_postfix(tokens))
    print("Tree form:")
    print(root.render_tree())
    print(f"Prefix expression: {root.prefix_expression()}")
    print(f"Infix expression: {root.infix_expression()}")
    print(f"Suffix expression: {root.suffix_expression()}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="expression_tree.py",
        description="Demonstrate expression tree construction",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    mode_group = parser.add_mutually_exclusive_group()
    mode_group.add_argument(
        "--prefix",
        action="store_true",
        default=False,
        help="Read the input as a prefix expression",
    )
    mode_group.add_argument(
        "--suffix",
        action="store_true",
        default=False,
        help="Read the input as a suffix expression",
    )

    main(parser.parse_args())
