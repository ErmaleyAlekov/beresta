"""Отдельный эксперимент с подсказками / Isolated schema hint experiment."""
import csv
from pathlib import Path
import subprocess
import tempfile
from lxml import etree

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[1]
SUITE = ROOT / 'tests/xsts/xmlschema2006-11-06'
XSI = '{http://www.w3.org/2001/XMLSchema-instance}'


def read(path):
    return etree.parse(str(path), etree.XMLParser(no_network=True, resolve_entities=False)).getroot()


def hints(file, folder):
    for i, element in enumerate(read(file).iter()):
        pairs = element.get(XSI + 'schemaLocation', '').split()
        assert len(pairs) % 2 == 0
        if XSI + 'noNamespaceSchemaLocation' in element.attrib:
            pairs.extend(['', element.get(XSI + 'noNamespaceSchemaLocation')])
        for ns, location in zip(pairs[::2], pairs[1::2]):
            path = (file.parent / location).resolve()
            if not path.is_relative_to(SUITE) or not path.is_file():
                raise ValueError(location)
            yield ns, path, False
        if element.tag == '{http://www.w3.org/2001/XMLSchema}schema':
            path = folder / ('inline-' + str(i) + '.xsd')
            path.write_bytes(etree.tostring(element, with_tail=False))
            yield element.get('targetNamespace', ''), path, True


def probe(exe, file, selected):
    result = subprocess.run([exe, SUITE, file, *selected.values()], check=True,
                            stdout=subprocess.PIPE, encoding='utf8', timeout=30)
    status, reason = result.stdout.split('\t', 1)
    names = '|'.join(p.name for p in selected.values())
    return [names, status, ' '.join(reason.split()).replace(str(SUITE), '.')]


def experiment(exe, folder, row):
    file = SUITE / row['file']
    group = [SUITE / p for p in row['schemas'].split('|') if p]
    fallback = {read(p).get('targetNamespace', ''): p for p in group}
    choices = list(hints(file, folder))
    for policy in ('first', 'last', 'last+inline'):
        selected = {}
        for ns, path, embedded in choices:
            if embedded and policy != 'last+inline':
                continue
            if policy != 'first' or ns not in selected:
                selected[ns] = path
        yield [row['id'], row['file'], row['actual'], policy, *probe(exe, file, fallback | selected)]


def run():
    with (OUT / 'xsts.csv').open(encoding='utf8', newline='') as stream:
        rows = [r for r in csv.DictReader(stream) if r['kind'] == 'instance' and r['beresta'] == 'fail']
    assert len(rows) == 15
    with tempfile.TemporaryDirectory(dir=ROOT / 'bin') as build, tempfile.TemporaryDirectory(dir=SUITE) as tmp:
        exe = Path(build) / 'probe.exe'
        subprocess.run(['g++', '-std=c++17', '-Iinclude', '-Itests/xsts/include', OUT / 'hint_probe.cpp',
                        'tests/xsts/obj/runner/schema_loading.o', 'bin/libberesta.a', '-o', exe], cwd=ROOT, check=True)
        results = [item for row in rows for item in experiment(exe, Path(tmp), row)]
    with (OUT / 'hints15.csv').open('w', encoding='utf-8-sig', newline='') as stream:
        writer = csv.writer(stream, lineterminator='\n')
        writer.writerow(['id', 'instance', 'baseline', 'policy', 'schemas', 'result', 'diagnostic'])
        writer.writerows(results)


if __name__ == '__main__':
    run()
