#!/usr/bin/env python3
import argparse
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile


def default_output_path(source_path: Path) -> Path:
    return source_path.with_suffix(".zip")


def add_file(zip_file: ZipFile, path: Path, archive_path: Path) -> None:
    zip_file.write(path, archive_path.as_posix())


def package_source(source_path: Path, output_path: Path, include_dsx_dir: Path) -> None:
    output_path.parent.mkdir(parents=True, exist_ok=True)

    with ZipFile(output_path, "w", compression=ZIP_DEFLATED) as zip_file:
        add_file(zip_file, source_path, Path(source_path.name))

        for header_path in sorted(include_dsx_dir.rglob("*")):
            if header_path.is_file():
                archive_path = Path("dsx") / header_path.relative_to(include_dsx_dir)
                add_file(zip_file, header_path, archive_path)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        prog="package.py",
        description="Package a C source file with the DSX headers.",
    )
    parser.add_argument("source", help="path to the input C source file")
    parser.add_argument(
        "-o",
        "--output",
        help="path to the output zip file; defaults to source path with .zip suffix",
    )
    return parser.parse_args()


def main() -> None:
    args = parse_args()
    project_dir = Path(__file__).resolve().parents[1]
    include_dsx_dir = project_dir / "include" / "dsx"

    source_path = Path(args.source).expanduser().resolve()
    output_path = (
        Path(args.output).expanduser().resolve()
        if args.output is not None
        else default_output_path(source_path)
    )

    if not source_path.exists():
        raise SystemExit(f"error: source file does not exist: {source_path}")
    if not source_path.is_file():
        raise SystemExit(f"error: source path is not a file: {source_path}")
    if source_path.suffix != ".c":
        raise SystemExit(f"error: source file must have a .c suffix: {source_path}")
    if not include_dsx_dir.is_dir():
        raise SystemExit(f"error: DSX include directory not found: {include_dsx_dir}")
    if output_path == source_path:
        raise SystemExit("error: output path must be different from source file")
    if output_path.is_dir():
        raise SystemExit(f"error: output path is a directory: {output_path}")

    package_source(source_path, output_path, include_dsx_dir)
    print(f"created {output_path}")


if __name__ == "__main__":
    main()
