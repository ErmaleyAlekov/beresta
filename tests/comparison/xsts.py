"""Сверка XSD 1.0 / XSD 1.0 comparison."""
from functools import lru_cache
import csv
import sys

from audit import Local, OUT, ROOT, run_suite, write_rows, xml

SUITE = ROOT / 'tests/xsts/xmlschema2006-11-06'
XS = '{http://www.w3.org/2001/XMLSchema}'
HOOK = ('std::vector<xsts::CaseResult> results = runSuite(catalog, arguments, xsts::GroupRunner(root, limitations, &timeout));', r"""
        std::ofstream audit(std::getenv("AUDIT_FILE"));
        std::vector<const xsts::TestCase*> owner(catalog.cases.size(), nullptr);
        for (const auto& group : catalog.groups)
            if (group.hasSchema)
                for (auto index : group.instanceCases)
                    owner.at(index) = &catalog.cases.at(group.schemaCase);
        for (const auto& result : results) {
            const auto& test = *result.testCase;
            auto schema = owner.at(&test - catalog.cases.data());
            if (int(test.kind) == 0) schema = &test;
            auto why = result.reason;
            for (auto& c : why) if (c == '\t' || c == '\r' || c == '\n') c = ' ';
            audit << test.id << '\t' << int(test.kind) << '\t' << int(test.expected)
                  << '\t' << int(result.verdict) << '\t' << result.actual << '\t' << why
                  << '\t' << test.location << '\t';
            if (schema) for (const auto& doc : schema->documents)
                audit << doc.lexically_relative(root).generic_u8string() << '|';
            audit << '\n';
        }
        audit.close();
""")


def document(path):
    parser = xml.XMLParser(no_network=True, resolve_entities=True)
    parser.resolvers.add(Local(SUITE))
    return xml.parse((SUITE / path).as_uri(), parser)


def schema_source(paths):
    if len(paths) == 1:
        return document(paths[0])
    root = xml.Element(XS + 'schema', nsmap={'xs': XS[1:-1]})
    namespaces = set()
    for path in paths:
        ns = document(path).getroot().get('targetNamespace')
        if ns and ns in namespaces:
            raise ValueError('duplicate import namespace')
        namespaces.add(ns)
        child = xml.SubElement(root, XS + ('import' if ns else 'include'))
        if ns:
            child.set('namespace', ns)
        child.set('schemaLocation', (SUITE / path).as_uri())
    parser = xml.XMLParser(no_network=True)
    parser.resolvers.add(Local(SUITE))
    return xml.fromstring(xml.tostring(root), parser)


def diagnostics(log):
    return ','.join(dict.fromkeys(e.type_name for e in log))


@lru_cache(maxsize=1)
def compile_schema(files):
    if not files:
        return None, 'unknown', 'NO_SCHEMA_DOCUMENT'
    try:
        schema = xml.XMLSchema(schema_source(files.split('|')))
        codes = diagnostics(schema.error_log)
        if incomplete(codes):
            return None, 'unknown', codes
        return schema, 'valid', codes
    except xml.XMLSchemaParseError as error:
        codes = diagnostics(error.error_log)
        return None, 'unknown' if incomplete(codes) else 'invalid', codes
    except (OSError, xml.XMLSyntaxError, ValueError) as error:
        return None, 'unknown', type(error).__name__


def incomplete(codes):
    return any(code in codes for code in ('IO_', 'WARN_SKIP_SCHEMA', 'WARN_UNLOCATED_SCHEMA'))


def reference(files, instance):
    schema, actual, codes = compile_schema(files)
    if instance is None:
        return actual, codes
    if schema is None:
        return 'unknown', 'NO_COMPILED_SCHEMA' if files else 'NO_SCHEMA_DOCUMENT'
    try:
        valid = schema.validate(document(instance))
        return 'valid' if valid else 'invalid', diagnostics(schema.error_log)
    except (OSError, xml.XMLSyntaxError, xml.XMLSchemaValidateError, ValueError) as error:
        return 'unknown', type(error).__name__


def compare(line):
    key, kind, expected, status, actual, why, file, files = line.split('\t')
    files = files.rstrip('|')
    kind = ('schema', 'instance')[int(kind)]
    expected = ('valid', 'invalid')[int(expected)]
    status = ('pass', 'fail', 'skip', 'limited')[int(status)]
    if status == 'pass':
        actual = expected
    elif status != 'fail':
        actual = ''
    why = ' '.join(why.replace(str(SUITE), '.').replace(SUITE.as_posix(), '.').split())
    return [key, kind, file, files, expected, status, actual, why]


def evaluate(row):
    ref, codes = reference(row[3], row[2] if row[1] == 'instance' else None)
    match = 'unknown' if ref == 'unknown' else 'pass' if ref == row[4] else 'fail'
    return row[:8] + [ref, match, codes]


if __name__ == '__main__':
    print(xml.LXML_VERSION, xml.LIBXML_VERSION, xml.LIBXML_COMPILED_VERSION)
    if sys.argv[1:] == ['--reference-only']:
        with (OUT / 'xsts.csv').open(encoding='utf8', newline='') as stream:
            rows = list(csv.reader(stream))[1:]
    else:
        lines = run_suite('xsts', HOOK, [SUITE.name, '--limitations', 'known_limitations.txt'])
        rows = list(map(compare, lines))
        (OUT / 'xsts.raw.tsv').unlink()
    assert len(rows) == len({row[0] for row in rows}) == 39420
    rows = list(map(evaluate, rows))
    write_rows('xsts.csv', 'id kind file schemas expected beresta actual reason libxml2 match diagnostics', rows)
