"""Check matching trials and summarize the union of covered instructions."""
import argparse
import csv
import filecmp
import json
from pathlib import Path

COLUMNS = ('cpu', 'ops', 'kicks', 'jets', 'burns', 'ford_misses', 'ford_hits', 'mug')
FIELDS = ('ops', 'calls', 'at_least_64', 'at_least_1024', 'outside')
METRICS = ('whole', 'slots', 'slots_result', 'used', 'used_result', 'loose_result',
           'output', 'combined', 'quiet', 'repeat', 'either')
SCOPE = ('squash_calls', 'squash_ops', 'local_keys')
COUNTS = ('calls', 'effects', 'reentries', 'keys', 'index_bytes')


def parse(path):
    rows = {}
    cover = {}
    trace = scope = None
    for line in (path / 'log').read_text(errors='replace').splitlines():
        words = line.split()
        if not words:
            continue
        if words[0] == 'TRACE':
            assert trace is None and len(words) == 10
            trace = list(map(int, words[1:-1]))
        elif words[0] == 'SCOPE':
            assert trace is not None and scope is None and len(words) == 4
            scope = list(map(int, words[1:]))
        elif words[0] == 'COVER':
            assert words[1] not in cover and scope is not None and len(words) == 7
            cover[words[1]] = dict(zip(FIELDS, map(int, words[2:]), strict=True))
        elif words[0] == 'READS':
            rev, agent = words[1:3]
            item = dict(zip(COLUMNS, [float(words[3]), *map(int, words[4:-1]), words[-1]],
                            strict=True))
            if trace:
                assert scope and 0 <= scope[1] <= item['ops']
                item.update(zip(SCOPE, scope, strict=True))
                entries, exits, depth, ops, effects, nested, keys, table = trace
                assert entries == exits and depth == 0 and ops == item['ops']
                assert entries >= item['kicks'] + item['burns']
                item.update(calls=entries, effects=effects, reentries=nested,
                            keys=keys, index_bytes=table)
            if cover:
                assert tuple(cover) == METRICS
                for record in cover.values():
                    assert 0 <= record['outside'] <= min(record['ops'], item['ops']-scope[1])
                    assert (0 <= record['at_least_1024'] <= record['at_least_64']
                            <= record['ops'] <= item['ops'])
                for key in ('whole', 'slots_result', 'used_result', 'loose_result', 'combined'):
                    assert cover[key]['ops'] <= cover['output']['ops']
                assert cover['slots_result']['ops'] <= cover['slots']['ops']
                assert cover['used_result']['ops'] <= cover['used']['ops']
                assert cover['combined']['ops'] >= max(cover[k]['ops'] for k in
                                                       ('whole', 'slots_result', 'used_result', 'quiet'))
                assert cover['either']['ops'] >= max(cover[k]['ops'] for k in
                                                     ('combined', 'repeat'))
                item['cover'] = cover
            assert (rev, agent) not in rows
            rows[rev, agent] = item
            cover = {}
            trace = scope = None
    assert not trace and not scope and not cover
    return rows


def summarize(rows):
    result = {}
    for (rev, agent), item in rows.items():
        totals = result.setdefault(rev, dict(agents=0, cpu=0., ops=0, kicks=0, jets=0,
                                             burns=0, ford_misses=0, ford_hits=0, cover={}))
        totals['agents'] += 1
        for key in COLUMNS[:-1]:
            totals[key] += item[key]
        if 'calls' in item:
            for key in ('calls', 'effects', 'reentries', 'squash_calls', 'squash_ops'):
                totals[key] = totals.get(key, 0) + item[key]
            for key in ('keys', 'index_bytes', 'local_keys'):
                totals[key] = max(totals.get(key, 0), item[key])
        for method, spans in item.get('cover', {}).items():
            t = totals['cover'].setdefault(method, dict.fromkeys(FIELDS, 0))
            for key in FIELDS:
                t[key] += spans[key]
    for row in result.values():
        row['cpu'] = round(row['cpu'], 6)
        for m in row['cover'].values():
            m['percent'] = round(m['ops'] * 100 / row['ops'], 4)
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('trace', type=Path)
    p.add_argument('control', type=Path, nargs='+')
    p.add_argument('--csv', type=Path, help='per-agent measurements')
    p.add_argument('--live', type=Path, help='output of live.py')
    p.add_argument('--plain', type=Path, help='release build without counters')
    p.add_argument('--retain', type=Path, help='counter control with temporary memos retained')
    args = p.parse_args()
    signals = parse(args.trace)
    assert list(signals) == [tuple(x.split()) for x in (args.trace / 'plan').read_text().splitlines()]
    index_sizes = {v['keys'] for v in signals.values() if v.get('cover')}
    assert len(index_sizes) == 1
    controls = {}
    changed = {}
    first = next(iter(signals))[0]
    for path in args.control:
        for pair, data in parse(path).items():
            controls[pair] = data
            if pair not in signals:
                continue
            rev, agent = pair
            observed = signals[pair]
            assert ('cover' in observed) == (rev != first)
            for key in COLUMNS[1:]:
                if data[key] != observed[key]:
                    raise ValueError((pair, key, data[key], observed[key]))
            jam = f'{rev}-{agent}.jam'
            if not filecmp.cmp(path / jam, args.trace / jam, shallow=False):
                raise ValueError(f'control output differs for {jam}')
            same = filecmp.cmp(path / jam, args.trace / f'{first}-{agent}.jam', shallow=False)
            changed.setdefault(rev, [])
            if not same:
                changed[rev].append(agent)
    assert signals.keys() <= controls.keys()
    if args.csv:
        with args.csv.open('x') as stream:
            w = csv.writer(stream, lineterminator='\n')
            w.writerow(['revision', 'agent', 'control_cpu', 'probe_cpu',
                        *COLUMNS[1:], *COUNTS, *SCOPE,
                        *(f'{m}_{k}' for m in METRICS for k in FIELDS)])
            for (rev, agent), item in signals.items():
                w.writerow([rev, agent, controls[rev, agent]['cpu'],
                            *(item[key] for key in (*COLUMNS, *COUNTS, *SCOPE)),
                            *(item.get('cover', {}).get(m, {}).get(k, '')
                              for m in METRICS for k in FIELDS)])
    results = dict(control=summarize({k: controls[k] for k in signals}),
                   trace=summarize(signals), changed=changed)
    for source in (args.plain, args.retain):
        if not source:
            continue
        run = parse(source)
        assert run.keys() == signals.keys()
        for rev, agent in signals:
            jam = f'{rev}-{agent}.jam'
            if not filecmp.cmp(source / jam, args.trace / jam, shallow=False):
                raise ValueError(f'{source} output differs for {jam}')
        if source == args.plain:
            results['plain_cpu_s'] = {r: t['cpu'] for r, t in summarize(run).items()}
        else:
            sizes = {w[1]: int(w[2]) for w in
                     (line.split() for line in (source / 'log').read_text().splitlines())
                     if w and w[0] == 'RETAIN'}
            assert set(sizes) == set(results['trace']) - {first}
            result = summarize(run)
            assert result[first]['ops'] == results['control'][first]['ops']
            results['retained'] = {
                r: dict(entries=sizes[r], ops=result[r]['ops'],
                        saved=results['control'][r]['ops'] - result[r]['ops'])
                for r in sizes
            }
    if args.live:
        live = [json.loads(line) for line in args.live.read_text().splitlines()]
        assert len(live) == len(results['trace'])
        assert {str(v['rev']) for v in live} == set(results['trace'])
        assert all(v['agents'] == 25 and v['init'] == '[0 %avow 0 %noun 0 0]' for v in live)
        results['live'] = {str(v['rev']): {k: v[k] for k in
                           ('agents', 'commit_s', 'activation_s', 'wall_s', 'worker_cpu_s',
                            'worker_peak_kib')} for v in live}
    print(json.dumps(results, indent=2))


if __name__ == '__main__':
    main()
