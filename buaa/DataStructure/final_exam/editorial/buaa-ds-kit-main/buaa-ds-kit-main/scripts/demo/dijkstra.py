#!/usr/bin/env python3
from __future__ import annotations

import argparse
import textwrap


GUIDANCE = """
input format:
  The script reads from stdin in the following format:
    <m>
    <u_1> <v_1> <w_1>
    <u_2> <v_2> <w_2>
    ...
    <u_m> <v_m> <w_m>
    <S>
  where `m` is the number of edges, node labels are strings without spaces,
  and each edge weight must be a non-negative integer. By default the edges
  are treated as a directed weighted graph; use `--undirected` to treat each
  input edge as bidirectional.
"""

INF = float("inf")


def tidy_text(text: str) -> str:
    return textwrap.dedent(text)


def read_graph() -> tuple[list[str], list[tuple[str, str, int]], str]:
    edge_count = int(input().strip())
    edges: list[tuple[str, str, int]] = []
    nodes: list[str] = []
    seen: set[str] = set()

    for _ in range(edge_count):
        u, v, weight_token = input().split()
        weight = int(weight_token)
        if weight < 0:
            raise SystemExit("Dijkstra does not support negative edge weights.")
        edges.append((u, v, weight))
        if u not in seen:
            seen.add(u)
            nodes.append(u)
        if v not in seen:
            seen.add(v)
            nodes.append(v)

    start = input().strip()
    if start and start not in seen:
        nodes.append(start)

    return nodes, edges, start


def build_weight_matrix(
    nodes: list[str],
    edges: list[tuple[str, str, int]],
    directed: bool,
) -> tuple[list[list[float]], dict[str, int]]:
    index_of = {node: idx for idx, node in enumerate(nodes)}
    size = len(nodes)
    weights = [[INF] * size for _ in range(size)]

    for idx in range(size):
        weights[idx][idx] = 0

    for u, v, weight in edges:
        left = index_of[u]
        right = index_of[v]
        if weight < weights[left][right]:
            weights[left][right] = weight
        if not directed and weight < weights[right][left]:
            weights[right][left] = weight

    return weights, index_of


def dijkstra(
    weights: list[list[float]],
    source: int,
) -> tuple[list[float], list[int | None]]:
    size = len(weights)
    dist = weights[source][:]
    prev: list[int | None] = [None] * size
    found = [False] * size

    for idx in range(size):
        if idx != source and dist[idx] < INF:
            prev[idx] = source

    dist[source] = 0
    found[source] = True

    for _ in range(size - 1):
        min_weight = INF
        candidate: int | None = None
        for idx in range(size):
            if not found[idx] and dist[idx] < min_weight:
                min_weight = dist[idx]
                candidate = idx

        if candidate is None:
            break

        found[candidate] = True
        for idx in range(size):
            if not found[idx] and min_weight + weights[candidate][idx] < dist[idx]:
                dist[idx] = min_weight + weights[candidate][idx]
                prev[idx] = candidate

    return dist, prev


def restore_path(
    nodes: list[str],
    prev: list[int | None],
    source: int,
    target: int,
) -> str | None:
    if target == source:
        return nodes[source]

    path_indices: list[int] = []
    current: int | None = target
    while current is not None:
        path_indices.append(current)
        if current == source:
            break
        current = prev[current]

    if not path_indices or path_indices[-1] != source:
        return None

    path_indices.reverse()
    return " -> ".join(nodes[idx] for idx in path_indices)


def main(args: argparse.Namespace) -> None:
    nodes, edges, start = read_graph()
    if not start:
        raise SystemExit("Starting node must not be empty.")

    weights, index_of = build_weight_matrix(nodes, edges, args.directed)
    source = index_of[start]
    dist, prev = dijkstra(weights, source)

    ordered_nodes = [start, *[node for node in nodes if node != start]]
    for node in ordered_nodes:
        target = index_of[node]
        path = restore_path(nodes, prev, source, target)
        if path is None or dist[target] == INF:
            print(f"{node}: unreachable (length = INF)")
            continue
        length = int(dist[target])
        print(f"{node}: {path} (length = {length})")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        prog="dijkstra.py",
        description="Demonstrate Dijkstra shortest path",
        epilog=tidy_text(GUIDANCE),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    graph_type_group = parser.add_mutually_exclusive_group()
    graph_type_group.add_argument(
        "--directed",
        dest="directed",
        action="store_true",
        default=True,
        help="Treat each input edge as a directed edge (default)",
    )
    graph_type_group.add_argument(
        "--undirected",
        dest="directed",
        action="store_false",
        help="Treat each input edge as an undirected edge",
    )

    main(parser.parse_args())
