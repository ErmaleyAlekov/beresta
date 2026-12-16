"""Сравнение версий XSD / Compare XSD versions."""
import csv
import gc
import sys
import warnings

from check400 import OUT, SUITE

sys.path.insert(0, str(OUT.parents[1] / 'bin/xsts400_pydeps'))
import xmlschema


def probe(cls, file):
    with warnings.catch_warnings(record=True) as caught:
        warnings.simplefilter('always')
        try:
            cls(SUITE / file, validation='strict', allow='local', use_fallback=False)
        except xmlschema.XMLSchemaException as exc:
            reason = str(exc).split('\n')[0]
            return type(exc).__name__ + ' ' + reason
        return 'warning ' + str(caught[0].message) if caught else 'valid'


def run():
    with (OUT / 'checks400.csv').open(encoding='utf8', newline='') as stream:
        rows = list(csv.DictReader(stream))
    for i, row in enumerate(rows):
        fields = [probe(cls, row['file']) for cls in (xmlschema.XMLSchema10, xmlschema.XMLSchema11)]
        yield [row['id'], *(s.replace(SUITE.as_uri(), '.').replace(str(SUITE), '.')
                            .replace(SUITE.as_posix(), '.') for s in fields)]
        if i % 10 == 0:
            gc.collect()


if __name__ == '__main__':
    print(xmlschema.__version__)
    results = list(run())
    with (OUT / 'versions400.csv').open('w', encoding='utf8', newline='') as stream:
        writer = csv.writer(stream, lineterminator='\n')
        writer.writerow(['id', 'xsd10', 'xsd11'])
        writer.writerows(results)
