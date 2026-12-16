"""Последовательное сравнение с libxml2 / Sequential libxml2 comparison."""
import csv
import os
from pathlib import Path
import subprocess
import tempfile
from urllib.parse import unquote, urlsplit

from lxml import etree as xml

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[1]
CTS = ROOT / 'tests/conformance/xmlconf'


class Local(xml.Resolver):
    def __init__(self, root):
        self.root = root.resolve()

    def resolve(self, url, public_id, context):
        uri = urlsplit(url)
        path = unquote(uri.path)
        if os.name == 'nt' and path.startswith('/') and path[2:3] == ':':
            path = path[1:]
        if uri.netloc or uri.scheme not in ('', 'file') or not Path(path).resolve().is_relative_to(self.root):
            raise OSError('outside suite')
        return None


def run_suite(name, hook, args):
    suite = ROOT / 'tests' / name
    source = (suite / 'src/main.cpp').read_text(encoding='utf-8-sig')
    marker, addition = hook
    assert source.count(marker) == 1
    with tempfile.TemporaryDirectory(dir=OUT) as folder:
        main = Path(folder) / 'main.cpp'
        exe = main.with_suffix('.exe')
        main.write_text('#include <cstdlib>\n' + source.replace(marker, marker + addition), encoding='utf-8')
        objects = sorted(p for p in (suite / 'obj').rglob('*.o') if p.name != 'main.o')
        subprocess.run(['g++', '-std=c++17', '-O2', '-Iinclude', '-I../../include',
                        main, *objects, '../../bin/libberesta.a', '-o', exe], cwd=suite, check=True)
        env = dict(os.environ, AUDIT_FILE=str(Path(folder) / 'rows.tsv'))
        result = subprocess.run([exe, *args], cwd=suite, env=env, stdout=subprocess.PIPE)
        summary = result.stdout.decode('utf8', 'replace').replace('\r\r\n', '\n').replace('\r\n', '\n')
        print(summary[-1200:])
        (OUT / (name + '.log.txt')).write_text(summary, encoding='utf8')
        if result.returncode not in (0, 1):
            result.check_returncode()
        data = Path(env['AUDIT_FILE']).read_text(encoding='utf8')
        if name == 'xsts':
            (OUT / 'xsts.raw.tsv').write_text(data, encoding='utf8', newline='')
        return data.removesuffix('\n').split('\n')


CTS_HOOK = ('results.push_back(runner.run(testCase));', r"""
            static std::ofstream audit(std::getenv("AUDIT_FILE"));
            auto why = results.back().reason;
            for (auto& c : why) if (c == '\t' || c == '\r' || c == '\n') c = ' ';
            audit << testCase.id << '\t' << testCase.location << '\t' << int(testCase.type)
                  << '\t' << testCase.namespaceAware << '\t' << int(results.back().verdict)
                  << '\t' << !testCase.output.empty() << '\t' << why << '\n';
""")


def reference(path, kind, ns):
    parser = xml.XMLParser(load_dtd=True, resolve_entities=True, no_network=True,
                           dtd_validation=kind in ('valid', 'invalid'), recover=False)
    parser.resolvers.add(Local(CTS))
    try:
        xml.parse(path.as_uri(), parser)
    except OSError:
        return 'unknown', 'IO'
    except xml.XMLSyntaxError:
        pass
    errors = [e for e in parser.error_log if e.level >= 2]
    codes = ','.join(dict.fromkeys(e.domain_name + '.' + e.type_name for e in errors))
    if any(e.domain_name == 'IO' for e in parser.error_log):
        return 'unknown', codes or 'IO'
    if not ns and any(e.domain_name == 'NAMESPACE' for e in errors):
        return 'unknown', codes
    if any(e.domain_name not in ('VALID', 'DTD') or e.level_name == 'FATAL' for e in errors):
        return 'not-wf', codes
    return ('invalid' if errors else 'valid' if kind in ('valid', 'invalid') else 'wf'), codes


def compare_cts(line):
    key, file, index, ns, verdict, output, reason = line.split('\t')
    kind = ('valid', 'invalid', 'not-wf', 'error')[int(index)]
    status = ('pass', 'fail', 'skip')[int(verdict)]
    actual, codes = reference(CTS / file, kind, ns == '1')
    match = 'unknown' if actual == 'unknown' else 'any' if kind == 'error' else (
        'pass' if actual == kind else 'fail')
    return [key, file, kind, ns, output, status, reason if status != 'pass' else '',
            actual, match, codes]


def write_rows(name, header, rows):
    with (OUT / name).open('w', encoding='utf8', newline='') as stream:
        writer = csv.writer(stream, lineterminator='\n')
        writer.writerow(header.split())
        writer.writerows(rows)


def audit_cts():
    print(xml.LXML_VERSION, xml.LIBXML_VERSION, xml.LIBXML_COMPILED_VERSION)
    lines = run_suite('conformance', CTS_HOOK, ['xmlconf'])
    rows = list(map(compare_cts, lines))
    assert len(rows) == len({r[0] for r in rows}) == 2585
    write_rows('cts.csv', 'id file expected ns output beresta reason libxml2 match diagnostics', rows)


if __name__ == '__main__':
    audit_cts()
