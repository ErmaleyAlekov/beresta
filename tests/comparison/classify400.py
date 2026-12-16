"""Причина первого отказа / Classify the first diagnostic."""
from collections import Counter
import csv
from check400 import OUT


GROUPS = {
    'Структура и текст': ('s4s-elt-',),
    'Запрещённый атрибут': ('s4s-att-not-allowed',),
    'Значение атрибута': ('s4s-att-invalid-value',),
    'XPath ограничений идентичности': ('c-general-xpath', 'c-selector-xpath'),
    'Содержимое и базовый тип': ('src-ct.', 'cos-ct-extends.', 'derivation-ok-restriction.5.'),
    'Атрибуты при ограничении типа': ('derivation-ok-restriction.',),
    'Дубли атрибутов': ('ag-props-correct.', 'ct-props-correct.4'),
    'Простые типы и фасеты': ('cos-st-restricts.', 'src-simple-type.', 'cos-applicable-facets'),
    'Группа all': ('cos-all-limited.',),
    'Однозначность модели UPA': ('cos-nonambig',),
    'Согласованность объявлений EDC': ('cos-element-consistent',),
    'Пространства имён import и include': ('src-import.', 'src-include.'),
    'Дубль глобального компонента': ('sch-props-correct.',),
    'Ссылка на NOTATION': ('src-resolve',),
    'Правила ID': ('ct-props-correct.5', 'e-props-correct.5'),
}


def classify(row, versions):
    name = row['id'].split('/')[-1]
    for version in ('xsd10', 'xsd11'):
        result = versions[version]
        if result != 'valid' and not result.startswith(('XMLSchemaParseError ', 'XMLSchemaModelError ')):
            raise ValueError((name, version, result))
    code = row['xerces'].partition(' ')[2].partition(':')[0]
    if name == 'particlesZ039':
        assert not row['xerces']
        code = 'derivation-ok-restriction.5.3 (W3C)'
    group = next(group for group, prefixes in GROUPS.items() if code.startswith(prefixes))
    status = 'Ошибка'
    if name == 'annotF001':
        status = 'Спорно'
    elif name in ('addB095', 'ctM004', 'elemZ032a', 'mgA016', 'mgO001', 'mgO018'):
        status = 'Разница версий'
    if ((versions['xsd10'] == 'valid') != (status == 'Спорно') or
            (versions['xsd11'] == 'valid') != (status != 'Ошибка')):
        raise ValueError((name, versions))
    return [status, group, row['id'], row['file'], code]


def read_table(name):
    with (OUT / name).open(encoding='utf8', newline='') as stream:
        return {r['id']: r for r in csv.DictReader(stream)}


if __name__ == '__main__':
    checks = read_table('checks400.csv')
    versions = read_table('versions400.csv')
    assert len(checks) == 400 and checks.keys() == versions.keys()
    rows = sorted(classify(row, versions[key]) for key, row in checks.items())
    print(Counter((r[0], r[1]) for r in rows))
    with (OUT / 'causes400.csv').open('w', encoding='utf-8-sig', newline='') as stream:
        writer = csv.writer(stream, lineterminator='\n')
        writer.writerow(['Вердикт', 'Причина', 'ID', 'Файл', 'Правило'])
        writer.writerows(rows)
