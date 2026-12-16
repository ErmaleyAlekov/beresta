"""Перепроверка 400 XSD / Cross-check the 400 XSD files."""
import csv
from pathlib import Path
import subprocess
import sys

OUT = Path(__file__).resolve().parent
SUITE = OUT.parent / 'xsts/xmlschema2006-11-06'


def check(java):
    with (OUT / 'xsts.csv').open(encoding='utf8', newline='') as stream:
        rows = [r for r in csv.DictReader(stream) if r['beresta'] == 'fail' and r['match'] == 'pass']
    if len(rows) != 400 or not all(r['kind'] == 'schema' and r['schemas'] == r['file']
                                   and r['expected'] == 'invalid' and r['actual'] == 'valid'
                                   and r['libxml2'] == 'invalid' for r in rows):
        raise ValueError('Состав выборки изменился')
    paths = ''.join(r['file'] + '\n' for r in rows)
    result = subprocess.run([java, '-Xmx256m', '-XX:ActiveProcessorCount=1', OUT / 'CheckSchemas.java'],
                            cwd=SUITE, input=paths, stdout=subprocess.PIPE, encoding='utf8', check=True)
    for row, line in zip(rows, result.stdout.removesuffix('\n').split('\n'), strict=True):
        errors, warnings = line.replace(str(SUITE), '.').replace(SUITE.as_posix(), '.').split('\t', 1)
        yield [row['id'], row['file'], row['diagnostics'], errors, warnings]


if __name__ == '__main__':
    records = list(check(sys.argv[1]))
    with (OUT / 'checks400.csv').open('w', encoding='utf8', newline='') as stream:
        writer = csv.writer(stream, lineterminator='\n')
        writer.writerow(['id', 'file', 'libxml2', 'xerces', 'warnings'])
        writer.writerows(records)
