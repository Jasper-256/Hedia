#!/usr/bin/env python3

# Copyright 2026 The Hedia Authors
# You can use, redistribute, and/or modify this source code under
# the terms of the GPL-3.0 license that can be found in the LICENSE file.
"""
Case-preserving rebrand of the upstream project name to Hedia, in both file
contents and file/directory names.

Used once to convert this repository, and at build time to convert
downloaded dependencies that still carry the upstream name (e.g. the
onboarding page tarball).

Left untouched on purpose:
  * URLs, hostnames and e-mail addresses (they point at live services),
  * upstream repository / package references (imputnet/..., @imput/...),
  * upstream copyright notices ("The <upstream> Authors").
"""

import argparse
import os
import re
import sys
from pathlib import Path

_OLD = 'hel' + 'ium'  # split so this file does not rewrite itself
_MAP = {
    _OLD: b'hedia',
    _OLD.capitalize(): b'Hedia',
    _OLD.upper(): b'HEDIA',
}
_NAME_RE = re.compile(_OLD.encode(), re.IGNORECASE)

_PROTECT_RE = re.compile(
    rb'|'.join([
        # full URLs
        rb'https?://(?:%\(\w+\)s|[^\s"\'<>()\[\]{}\\`])+',
        # e-mail addresses
        rb'[A-Za-z0-9_.+-]+@[A-Za-z0-9-]+(?:\.[A-Za-z0-9-]+)+',
        # bare hostnames
        rb'\b(?:[A-Za-z0-9-]+\.)+(?:computer|net|com|org|io|dev)\b',
        # upstream repositories and npm packages
        rb'@?\bimput(?:net)?[/+]' + _OLD.encode() + rb'[\w.@-]*',
        # upstream copyright holder
        rb'The ' + _OLD.capitalize().encode() + rb' Authors',
    ]),
    re.IGNORECASE)


def _sub_name(match):
    word = match.group(0).decode()
    if word in _MAP:
        return _MAP[word]
    raise ValueError(f'unexpected casing: {word!r}')


def rebrand_bytes(data):
    """Rebrands a bytes object, skipping protected spans."""
    out = []
    pos = 0
    for prot in _PROTECT_RE.finditer(data):
        out.append(_NAME_RE.sub(_sub_name, data[pos:prot.start()]))
        out.append(prot.group(0))
        pos = prot.end()
    out.append(_NAME_RE.sub(_sub_name, data[pos:]))
    return b''.join(out)


def rebrand_str(text):
    """Rebrands a str (e.g. a path)."""
    return rebrand_bytes(text.encode()).decode()


def _is_binary(data):
    return b'\0' in data[:8192]


def iter_files(root, exclude):
    """Yields all files (and symlinks) under root, relative to root."""
    for dirpath, dirnames, filenames in os.walk(root):
        rel_dir = Path(dirpath).relative_to(root)
        dirnames[:] = [d for d in dirnames if str(rel_dir / d) not in exclude and d != '.git']
        for name in filenames:
            rel = rel_dir / name
            if str(rel) not in exclude:
                yield rel


def rebrand_tree(root, exclude=(), rename=True, dry_run=False):
    """Rebrands contents and names of all files under root."""
    root = Path(root)
    exclude = set(exclude)
    changed = renamed = 0

    files = list(iter_files(root, exclude))
    for rel in files:
        path = root / rel
        if path.is_symlink():
            target = os.readlink(path)
            new_target = rebrand_str(target)
            if new_target != target and not dry_run:
                path.unlink()
                path.symlink_to(new_target)
            continue
        data = path.read_bytes()
        if _is_binary(data) or not _NAME_RE.search(data):
            continue
        new = rebrand_bytes(data)
        if new != data:
            changed += 1
            if not dry_run:
                path.write_bytes(new)

    if rename:
        for rel in files:
            new_rel = Path(rebrand_str(str(rel)))
            if new_rel == rel:
                continue
            renamed += 1
            if not dry_run:
                (root / new_rel).parent.mkdir(parents=True, exist_ok=True)
                os.rename(root / rel, root / new_rel)
        if not dry_run:
            for dirpath, _, _ in sorted(os.walk(root), key=lambda x: -len(x[0])):
                if _NAME_RE.search(Path(dirpath).name.encode()) and not os.listdir(dirpath):
                    os.rmdir(dirpath)

    print(f'rebrand: {changed} files rewritten, {renamed} files renamed in {root}')


def main():
    """CLI entrypoint"""
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('tree', type=Path, help='Directory to rebrand in place')
    parser.add_argument('--exclude',
                        action='append',
                        default=[],
                        help='Path (relative to tree) to skip; may be repeated')
    parser.add_argument('--no-rename', action='store_true', help='Only rewrite file contents')
    parser.add_argument('--dry-run', action='store_true')
    args = parser.parse_args()

    if not args.tree.is_dir():
        print(f'{args.tree} is not a directory', file=sys.stderr)
        return 1
    rebrand_tree(args.tree, args.exclude, not args.no_rename, args.dry_run)
    return 0


if __name__ == '__main__':
    sys.exit(main())
