"""Synthetic edge cases and independent checks on the published aggregates."""
import csv
import json
from pathlib import Path
import unittest

import numpy as np

import ranges
from report import FIELDS, METRICS

DATA = Path(__file__).parent / 'data'


def rows(*items):
    return np.array(list(items), dtype=ranges.ROW)


class Analysis(unittest.TestCase):
    def test_tail_and_siblings(self):
        r = rows((0, 2, 0, 0, 0, 0, 0), (3, 6, 0, 0, 0, 0, 0),
                 (2, 6, 0, 0, 0, 0, 0), (0, 6, 0, 0, 0, 0, 0),
                 (6, 9, 0, 0, 0, 0, 0))
        self.assertEqual([3, 4], ranges.outer(r, [1, 1, 1, 1, 1]).tolist())
        self.assertEqual([0, 1, 4], ranges.outer(r, [1, 1, 0, 0, 1]).tolist())
        self.assertEqual([2, 4], ranges.outer(r, [0, 1, 1, 0, 1]).tolist())
        self.assertEqual([], ranges.outer(r, [0] * 5).tolist())

    def test_matching_and_flags(self):
        # Same input, conflicting baseline outputs. Changed answer. New key.
        # FAST check, registration, print, clean. Flags propagate in either direction.
        t = ranges.FAST
        old = rows((0, 1, 1, 3, 8, 0, 0), (1, 2, 1, 3, 9, 0, 0),
                   (2, 3, 2, 3, 8, 0, 0), (3, 4, 4, 3, 8, 0, t),
                   (4, 5, 5, 3, 8, 0, 0), (5, 6, 6, 3, 8, 0, 2),
                   (6, 7, 7, 3, 8, 0, 0))
        new = rows((0, 1, 1, 3, 8, 0, 0), (1, 2, 2, 3, 9, 0, 0),
                   (2, 3, 3, 3, 8, 0, 0), (3, 4, 4, 3, 8, 0, 0),
                   (4, 5, 5, 3, 8, 0, t | ranges.MINE), (5, 6, 6, 3, 8, 0, 0),
                   (6, 7, 7, 3, 8, 0, 0), (7, 8, 7, 4, 8, 0, 0))
        info, result = {}, dict(ops=8)
        table = ranges.index(old, info, (1,), True)
        ranges.compare(new, table, result, (1,))
        self.assertEqual(info['conflicts'], 1)
        self.assertEqual(result['matching_inputs'], 5)
        self.assertEqual(result['differing_outputs'], 1)
        self.assertEqual([v['ops'] for v in result['cover'][1].values()], [1, 2, 3, 4])
        self.assertEqual(result['selected']['longest_256']['ops'], 2)
        empty = ranges.index(rows(), {}, (1,), True)
        ranges.compare(new, empty, result, (1,))
        self.assertEqual(result['cover'][1]['unrestricted']['ops'], 0)

    def test_select_tie(self):
        cost = np.array([5, 4, 5, 9, 12, 5])
        eligible = np.array([True, True, True, True, False, True])
        self.assertEqual(np.flatnonzero(ranges.select(cost, eligible, 3)).tolist(), [0, 2, 3])


class Evidence(unittest.TestCase):
    def test_series(self):
        for name in ('develop', 'squash', 'stack', 'role-develop', 'role-squash', 'role-stack'):
            with self.subTest(series=name):
                self.check_series(DATA / name)

    def check_series(self, path):
        info = json.loads((path / 'results.json').read_text())
        role = path.name.startswith('role-')
        revs = {'2', '3'} if role else set('234567')
        self.assertEqual(set(info['trace']), revs)
        with (path / 'agents.csv').open() as f:
            data = list(csv.DictReader(f))
        self.assertEqual(len(data), 25 * len(revs))
        agents = {row['agent'] for row in data}
        self.assertEqual(len(agents), 25)
        self.assertIn('notes', agents)
        for rev, block in info['trace'].items():
            changes = {'2': 0, '3': 1 if role else 4, '4': 1, '5': 4, '6': 0, '7': 16}
            self.assertEqual(len(info['changed'][rev]), changes[rev])
            self.assertEqual(info['live'][rev]['agents'], 25)
            subset = [row for row in data if row['revision'] == rev]
            self.assertEqual({row['agent'] for row in subset}, agents)
            for col in ('ops', 'kicks', 'burns', 'jets', 'ford_hits', 'ford_misses'):
                self.assertEqual(sum(int(r[col]) for r in subset), block[col])
                self.assertEqual(block[col], info['control'][rev][col])
            if rev == '2':
                self.assertFalse(block['cover'])
                continue
            self.assertEqual(set(block['cover']), set(METRICS))
            for metric, values in block['cover'].items():
                for col in FIELDS:
                    self.assertEqual(sum(int(r[f'{metric}_{col}']) for r in subset), values[col])
                self.assertLessEqual(values['ops'], block['ops'])
                self.assertEqual(round(100 * values['ops'] / block['ops'], 4), values['percent'])
        for filename in ('memos.json', 'ranges.json', 'roads.json'):
            file = path / filename
            if not file.is_file():
                continue
            details = json.loads(file.read_text())
            self.assertEqual(set(details), revs - {'2'} if filename == 'roads.json' else revs)
            for rev, row in details.items():
                self.assertEqual(row['ops'], info['trace'][rev]['ops'])
                if filename == 'roads.json':
                    self.assertLessEqual(row['repeated_ops'], row['covered'])
                    self.assertLessEqual(row['covered'], row['ops'])
                    self.assertLessEqual(row['repeats'], row['calls'])
                elif rev == '2':
                    self.assertEqual(row['conflicts'], 0)
                else:
                    self.assertEqual(row['differing_outputs'], 0)
                    for m in row['cover'].values():
                        covered = [m[mode]['ops'] for mode in
                                   ('no_tags', 'cached_fast', 'any_fast', 'unrestricted')]
                        self.assertEqual(covered, sorted(covered))
                        self.assertLessEqual(covered[-1], row['ops'])


if __name__ == '__main__':
    unittest.main()
