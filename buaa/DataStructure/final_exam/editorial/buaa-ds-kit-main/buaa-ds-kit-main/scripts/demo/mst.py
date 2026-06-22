#!/usr/bin/env python3
from __future__ import annotations

import argparse
import textwrap
from dataclasses import dataclass


GUIDANCE = """
input format:
  The script reads from stdin in the following format:
    <m>
    <u_1> <v_1> <w_1>
    <u_2> <v_2> <w_2>
    ...
    <u_m> <v_m> <w_m>
  where `m` is the number of edges, node labels are strings without spaces,
  and each edge weight must be an integer. The edges are treated as an
  undirected weighted graph.
"""


def tidy_text(text: str) -> str:
    return textwrap.dedent(text)


@dataclass(frozen=True, slots=True)
class Edge:
    u: str
    v: str
    w: int
    order: int


def read_edges() -> tuple[list[Edge], list[str]]:
    edge_count = int(input().strip())
    edges: list[Edge] = []
    nodes: list[str] = []
    seen: set[str] = set()

    for order in range(edge_count):
        u, v, weight_token = input().split()
        weight = int(weight_token)
        edges.append(Edge(u, v, weight, order))
        if u not in seen:
            seen.add(u)
            nodes.append(u)
        if v not in seen:
            seen.add(v)
            nodes.append(v)

    return edges, nodes


def find(parent: list[int], node: int) -> int:
    if parent[node] != node:
        parent[node] = find(parent, parent[node])
    return parent[node]


def union(parent: list[int], rank: list[int], left: int, right: int) -> bool:
    left_root = find(parent, left)
    right_root = find(parent, right)
    if left_root == right_root:
        return False

    if rank[left_root] < rank[right_root]:
        parent[left_root] = right_root
    elif rank[left_root] > rank[right_root]:
        parent[right_root] = left_root
    else:
        parent[right_root] = left_root
        rank[left_root] += 1
    return True


def build_mst(edges: list[Edge], nodes: list[str]) -> list[Edge]:
    index_of = {node: idx for idx, node in enumerate(nodes)}
    parent = list(range(len(nodes)))
    rank = [0] * len(nodes)
    mst_edges: list[Edge] = []

    for edge in sorted(edges, key=lambda item: (item.w, item.order)):
        if union(parent, rank, index_of[edge.u], index_of[edge.v]):
            mst_edges.append(edge)
            if len(mst_edges) == len(nodes) - 1:
                break

    if len(nodes) > 1 and len(mst_edges) != len(nodes) - 1:
        raise SystemExit("Input graph is disconnected; MST does not exist.")

    return mst_edges


def main() -> None:
    edges, nodes = read_edges()
    mst_edges = build_mst(edges, nodes)
    total_weight = sum(edge.w for edge in mst_edges)

    print("MST edges:")
    for edge in mst_edges:
        print(f"{edge.u} --({edge.w})-- {edge.v}")
    print(f"Total weight: {total_weight}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="mst.py",
        description="Demonstrate minimum spanning tree construction",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.parse_args()

    main()
