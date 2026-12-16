# Берёста: соответствие W3C XML Schema Test Suite

Прогон tools/run_metrics.py учитывает требование schZ012 о совпадении имён без учёта регистра. Если имена различаются по регистру, как в CI на Linux, скрипт создаёт недостающие временные ссылки `schZ012_A.xsd`, `Schz012_b.xsd`, `Schz012_C.xsd` на `schZ012_a.xsd`, `schZ012_b.xsd`, `schZ012_c.xsd` соответственно. На Windows с обычными настройками эти имена совпадают без ссылок. [Исходный прогон Linux на 8eb8c7d](https://github.com/ErmaleyAlekov/beresta/actions/runs/49800700249) дал 27 расхождений, включая три ошибки загрузки schZ012.

Набор: xsts-2007-06-20 (XML Schema 1.0, 2-я редакция). Процент считается от
применимых случаев: пропущенные и упёршиеся в сознательные ограничения
в знаменатель не входят. Отчёт создан прогонщиком tests/xsts (make run).

## По категориям

| Группа | Прошло | Провал | Ограничение | Пропуск | Процент |
|---|---:|---:|---:|---:|---:|
| instanceTest invalid | 10912 | 15 | 26 | 169 | 99.9% |
| instanceTest valid | 13821 | 0 | 27 | 122 | 100.0% |
| schemaTest invalid | 2468 | 9 | 247 | 6 | 99.6% |
| schemaTest valid | 10953 | 0 | 57 | 588 | 100.0% |
| **Итого** | 38154 | 24 | 357 | 885 | 99.9% |

## По наборам

| Группа | Прошло | Провал | Ограничение | Пропуск | Процент |
|---|---:|---:|---:|---:|---:|
| AGroupDef | 19 | 0 | 0 | 0 | 100.0% |
| AttrDecl | 178 | 0 | 0 | 0 | 100.0% |
| AttrUse | 9 | 0 | 0 | 0 | 100.0% |
| BoeingXSDTestCases | 18 | 0 | 0 | 0 | 100.0% |
| CType | 85 | 0 | 0 | 0 | 100.0% |
| ElemDecl | 460 | 0 | 4 | 0 | 100.0% |
| IdConstrDefs | 48 | 0 | 0 | 0 | 100.0% |
| MGroup | 78 | 0 | 1 | 0 | 100.0% |
| MGroupDef | 33 | 0 | 0 | 0 | 100.0% |
| MS-Additional2006-07-15 | 421 | 14 | 8 | 7 | 96.8% |
| MS-Annotations2006-07-15 | 76 | 1 | 2 | 1 | 98.7% |
| MS-Attribute2006-07-15 | 400 | 0 | 2 | 1 | 100.0% |
| MS-AttributeGroup2006-07-15 | 147 | 0 | 0 | 0 | 100.0% |
| MS-ComplexType2006-07-15 | 806 | 1 | 0 | 5 | 99.9% |
| MS-DataTypes2006-07-15 | 3378 | 0 | 66 | 16 | 100.0% |
| MS-Element2006-07-15 | 502 | 2 | 6 | 20 | 99.6% |
| MS-Errata102006-07-15 | 30 | 0 | 1 | 0 | 100.0% |
| MS-Group2006-07-15 | 343 | 1 | 0 | 0 | 99.7% |
| MS-IdentityConstraint2006-07-15 | 1057 | 0 | 0 | 7 | 100.0% |
| MS-ModelGroups2006-07-15 | 594 | 3 | 2 | 0 | 99.5% |
| MS-Notations2006-07-15 | 119 | 0 | 0 | 0 | 100.0% |
| MS-Particles2006-07-15 | 1125 | 0 | 233 | 20 | 100.0% |
| MS-Regex2006-07-15 | 3460 | 0 | 2 | 715 | 100.0% |
| MS-Schema2006-07-15 | 145 | 2 | 18 | 0 | 98.6% |
| MS-SimpleType2006-07-15 | 430 | 0 | 9 | 2 | 100.0% |
| MS-Wildcards2006-07-15 | 433 | 0 | 0 | 1 | 100.0% |
| NIST2004-01-14 | 23080 | 0 | 0 | 90 | 100.0% |
| Notation | 21 | 0 | 0 | 0 | 100.0% |
| SType | 335 | 0 | 3 | 0 | 100.0% |
| Schema | 12 | 0 | 0 | 0 | 100.0% |
| Wildcard | 61 | 0 | 0 | 0 | 100.0% |
| suntest | 251 | 0 | 0 | 0 | 100.0% |
| **Итого** | 38154 | 24 | 357 | 885 | 99.9% |

## По каталогам данных

| Группа | Прошло | Провал | Ограничение | Пропуск | Процент |
|---|---:|---:|---:|---:|---:|
| boeingData/ipo1 | 3 | 0 | 0 | 0 | 100.0% |
| boeingData/ipo2 | 3 | 0 | 0 | 0 | 100.0% |
| boeingData/ipo3 | 3 | 0 | 0 | 0 | 100.0% |
| boeingData/ipo4 | 3 | 0 | 0 | 0 | 100.0% |
| boeingData/ipo5 | 3 | 0 | 0 | 0 | 100.0% |
| boeingData/ipo6 | 3 | 0 | 0 | 0 | 100.0% |
| msData/additional | 421 | 14 | 8 | 7 | 96.8% |
| msData/annotations | 76 | 1 | 2 | 1 | 98.7% |
| msData/attribute | 400 | 0 | 2 | 1 | 100.0% |
| msData/attributeGroup | 147 | 0 | 0 | 0 | 100.0% |
| msData/complexType | 806 | 1 | 0 | 5 | 99.9% |
| msData/datatypes | 3378 | 0 | 66 | 16 | 100.0% |
| msData/element | 502 | 2 | 6 | 20 | 99.6% |
| msData/errata10 | 30 | 0 | 1 | 0 | 100.0% |
| msData/group | 343 | 1 | 0 | 0 | 99.7% |
| msData/identityConstraint | 1057 | 0 | 0 | 7 | 100.0% |
| msData/modelGroups | 594 | 3 | 2 | 0 | 99.5% |
| msData/notations | 119 | 0 | 0 | 0 | 100.0% |
| msData/particles | 1125 | 0 | 233 | 20 | 100.0% |
| msData/regex | 3460 | 0 | 2 | 715 | 100.0% |
| msData/schema | 145 | 2 | 18 | 0 | 98.6% |
| msData/simpleType | 430 | 0 | 9 | 2 | 100.0% |
| msData/wildcards | 433 | 0 | 0 | 1 | 100.0% |
| nistData/atomic | 11746 | 0 | 0 | 90 | 100.0% |
| nistData/list | 10854 | 0 | 0 | 0 | 100.0% |
| nistData/union | 480 | 0 | 0 | 0 | 100.0% |
| sunData/AGroupDef | 19 | 0 | 0 | 0 | 100.0% |
| sunData/AttrDecl | 178 | 0 | 0 | 0 | 100.0% |
| sunData/AttrUse | 9 | 0 | 0 | 0 | 100.0% |
| sunData/CType | 85 | 0 | 0 | 0 | 100.0% |
| sunData/ElemDecl | 460 | 0 | 4 | 0 | 100.0% |
| sunData/IdConstrDefs | 48 | 0 | 0 | 0 | 100.0% |
| sunData/MGroup | 78 | 0 | 1 | 0 | 100.0% |
| sunData/MGroupDef | 33 | 0 | 0 | 0 | 100.0% |
| sunData/Notation | 21 | 0 | 0 | 0 | 100.0% |
| sunData/SType | 335 | 0 | 3 | 0 | 100.0% |
| sunData/Schema | 12 | 0 | 0 | 0 | 100.0% |
| sunData/Wildcard | 61 | 0 | 0 | 0 | 100.0% |
| sunData/combined | 251 | 0 | 0 | 0 | 100.0% |
| **Итого** | 38154 | 24 | 357 | 885 | 99.9% |

## По возможностям (метки по тексту документов, пересекаются)

| Группа | Прошло | Провал | Ограничение | Пропуск | Процент |
|---|---:|---:|---:|---:|---:|
| abstract | 125 | 0 | 9 | 9 | 100.0% |
| block/final | 561 | 0 | 22 | 11 | 100.0% |
| redefine | 151 | 0 | 17 | 3 | 100.0% |
| substitutionGroup | 357 | 0 | 12 | 19 | 100.0% |
| xsi:type | 263 | 0 | 2 | 9 | 100.0% |

## Пропущенные случаи

- спорный случай (status="queried"): ожидание не подтверждено W3C: 885

## Сознательные ограничения

- **xs:redefine без ссылки на себя проверяется частично как ограничение (src-redefine.6.2, 7.2)** — 6: `MS-Schema2006-07-15/schL1/schL1` `MS-Schema2006-07-15/schL3/schL3` `MS-Schema2006-07-15/schL5/schL5` `MS-Schema2006-07-15/schL6/schL6` `MS-Schema2006-07-15/schL10/schL10` `MS-Schema2006-07-15/schM5/schM5`
- **корректность ограничения модели (cos-particle-restrict) проверяется частично** — 230: `MS-Additional2006-07-15/addB118/addB118` `MS-Element2006-07-15/elemZ026/elemZ026` `MS-Element2006-07-15/elemZ027_c/elemZ027_c` `MS-Particles2006-07-15/particlesEb040/particlesEb040` `MS-Particles2006-07-15/particlesHa021/particlesHa021` `MS-Particles2006-07-15/particlesHa052/particlesHa052` `MS-Particles2006-07-15/particlesHa071/particlesHa071` `MS-Particles2006-07-15/particlesHa081/particlesHa081` `MS-Particles2006-07-15/particlesHa082/particlesHa082` `MS-Particles2006-07-15/particlesHa083/particlesHa083` `MS-Particles2006-07-15/particlesHa101/particlesHa101` `MS-Particles2006-07-15/particlesHa102/particlesHa102` `MS-Particles2006-07-15/particlesHa103/particlesHa103` `MS-Particles2006-07-15/particlesHa121/particlesHa121` `MS-Particles2006-07-15/particlesHa140/particlesHa140` `MS-Particles2006-07-15/particlesHa143/particlesHa143` `MS-Particles2006-07-15/particlesHa144/particlesHa144` `MS-Particles2006-07-15/particlesHa147/particlesHa147` `MS-Particles2006-07-15/particlesHa161/particlesHa161` `MS-Particles2006-07-15/particlesHa162/particlesHa162` `MS-Particles2006-07-15/particlesHa163/particlesHa163` `MS-Particles2006-07-15/particlesHa164/particlesHa164` `MS-Particles2006-07-15/particlesHa168/particlesHa168` `MS-Particles2006-07-15/particlesHa181/particlesHa181` `MS-Particles2006-07-15/particlesHa182/particlesHa182` `MS-Particles2006-07-15/particlesHa183/particlesHa183` `MS-Particles2006-07-15/particlesHa187/particlesHa187` `MS-Particles2006-07-15/particlesHa189/particlesHa189` `MS-Particles2006-07-15/particlesHb001/particlesHb001` `MS-Particles2006-07-15/particlesHb002/particlesHb002` `MS-Particles2006-07-15/particlesHb003/particlesHb003` `MS-Particles2006-07-15/particlesHb004/particlesHb004` `MS-Particles2006-07-15/particlesHb006/particlesHb006` `MS-Particles2006-07-15/particlesHb007/particlesHb007` `MS-Particles2006-07-15/particlesHb008/particlesHb008` `MS-Particles2006-07-15/particlesHb009/particlesHb009` `MS-Particles2006-07-15/particlesHb011/particlesHb011` `MS-Particles2006-07-15/particlesIa006/particlesIa006` `MS-Particles2006-07-15/particlesIa008/particlesIa008` `MS-Particles2006-07-15/particlesIb006/particlesIb006` `MS-Particles2006-07-15/particlesIb007/particlesIb007` `MS-Particles2006-07-15/particlesIc002/particlesIc002` `MS-Particles2006-07-15/particlesIc004/particlesIc004` `MS-Particles2006-07-15/particlesId012/particlesId012` `MS-Particles2006-07-15/particlesIe006/particlesIe006` `MS-Particles2006-07-15/particlesIe009/particlesIe009` `MS-Particles2006-07-15/particlesIe012/particlesIe012` `MS-Particles2006-07-15/particlesIe014/particlesIe014` `MS-Particles2006-07-15/particlesIf007/particlesIf007` `MS-Particles2006-07-15/particlesIf008/particlesIf008` `MS-Particles2006-07-15/particlesIf009/particlesIf009` `MS-Particles2006-07-15/particlesIg004/particlesIg004` `MS-Particles2006-07-15/particlesIg006/particlesIg006` `MS-Particles2006-07-15/particlesIg007/particlesIg007` `MS-Particles2006-07-15/particlesIg008/particlesIg008` `MS-Particles2006-07-15/particlesIg009/particlesIg009` `MS-Particles2006-07-15/particlesIg010/particlesIg010` `MS-Particles2006-07-15/particlesIg013/particlesIg013` `MS-Particles2006-07-15/particlesIg016/particlesIg016` `MS-Particles2006-07-15/particlesIj003/particlesIj003` `MS-Particles2006-07-15/particlesIj004/particlesIj004` `MS-Particles2006-07-15/particlesIj007/particlesIj007` `MS-Particles2006-07-15/particlesIj008/particlesIj008` `MS-Particles2006-07-15/particlesIj009/particlesIj009` `MS-Particles2006-07-15/particlesIj010/particlesIj010` `MS-Particles2006-07-15/particlesIj011/particlesIj011` `MS-Particles2006-07-15/particlesIj012/particlesIj012` `MS-Particles2006-07-15/particlesIj013/particlesIj013` `MS-Particles2006-07-15/particlesIj015/particlesIj015` `MS-Particles2006-07-15/particlesIj016/particlesIj016` `MS-Particles2006-07-15/particlesIk002/particlesIk002` `MS-Particles2006-07-15/particlesIk003/particlesIk003` `MS-Particles2006-07-15/particlesIk005/particlesIk005` `MS-Particles2006-07-15/particlesIk006/particlesIk006` `MS-Particles2006-07-15/particlesIk007/particlesIk007` `MS-Particles2006-07-15/particlesIk008/particlesIk008` `MS-Particles2006-07-15/particlesIk009/particlesIk009` `MS-Particles2006-07-15/particlesIk010/particlesIk010` `MS-Particles2006-07-15/particlesIk011/particlesIk011` `MS-Particles2006-07-15/particlesIk013/particlesIk013` `MS-Particles2006-07-15/particlesIk015/particlesIk015` `MS-Particles2006-07-15/particlesIk016/particlesIk016` `MS-Particles2006-07-15/particlesIk019/particlesIk019` `MS-Particles2006-07-15/particlesIk020/particlesIk020` `MS-Particles2006-07-15/particlesIk021/particlesIk021` `MS-Particles2006-07-15/particlesIk022/particlesIk022` `MS-Particles2006-07-15/particlesIk024/particlesIk024` `MS-Particles2006-07-15/particlesIk025/particlesIk025` `MS-Particles2006-07-15/particlesIk027/particlesIk027` `MS-Particles2006-07-15/particlesJa012/particlesJa012` `MS-Particles2006-07-15/particlesJb009/particlesJb009` `MS-Particles2006-07-15/particlesJb012/particlesJb012` `MS-Particles2006-07-15/particlesJc012/particlesJc012` `MS-Particles2006-07-15/particlesJd006/particlesJd006` `MS-Particles2006-07-15/particlesJd009/particlesJd009` `MS-Particles2006-07-15/particlesJd012/particlesJd012` `MS-Particles2006-07-15/particlesJd014/particlesJd014` `MS-Particles2006-07-15/particlesJe012/particlesJe012` `MS-Particles2006-07-15/particlesJf009/particlesJf009` `MS-Particles2006-07-15/particlesJf012/particlesJf012` `MS-Particles2006-07-15/particlesJg001/particlesJg001` `MS-Particles2006-07-15/particlesJh001/particlesJh001` `MS-Particles2006-07-15/particlesJj012/particlesJj012` `MS-Particles2006-07-15/particlesJk009/particlesJk009` `MS-Particles2006-07-15/particlesJk012/particlesJk012` `MS-Particles2006-07-15/particlesJl002/particlesJl002` `MS-Particles2006-07-15/particlesJl003/particlesJl003` `MS-Particles2006-07-15/particlesJn009/particlesJn009` `MS-Particles2006-07-15/particlesJq009/particlesJq009` `MS-Particles2006-07-15/particlesJs002/particlesJs002` `MS-Particles2006-07-15/particlesJs003/particlesJs003` `MS-Particles2006-07-15/particlesK004/particlesK004` `MS-Particles2006-07-15/particlesK006/particlesK006` `MS-Particles2006-07-15/particlesL001/particlesL001` `MS-Particles2006-07-15/particlesL002/particlesL002` `MS-Particles2006-07-15/particlesL004/particlesL004` `MS-Particles2006-07-15/particlesL005/particlesL005` `MS-Particles2006-07-15/particlesL008/particlesL008` `MS-Particles2006-07-15/particlesL009/particlesL009` `MS-Particles2006-07-15/particlesL010/particlesL010` `MS-Particles2006-07-15/particlesL011/particlesL011` `MS-Particles2006-07-15/particlesL014/particlesL014` `MS-Particles2006-07-15/particlesL015/particlesL015` `MS-Particles2006-07-15/particlesL016/particlesL016` `MS-Particles2006-07-15/particlesL019/particlesL019` `MS-Particles2006-07-15/particlesL020/particlesL020` `MS-Particles2006-07-15/particlesL022/particlesL022` `MS-Particles2006-07-15/particlesL024/particlesL024` `MS-Particles2006-07-15/particlesL026/particlesL026` `MS-Particles2006-07-15/particlesL027/particlesL027` `MS-Particles2006-07-15/particlesL030/particlesL030` `MS-Particles2006-07-15/particlesL031/particlesL031` `MS-Particles2006-07-15/particlesL032/particlesL032` `MS-Particles2006-07-15/particlesM001/particlesM001` `MS-Particles2006-07-15/particlesM033/particlesM033` `MS-Particles2006-07-15/particlesM034/particlesM034` `MS-Particles2006-07-15/particlesOa007/particlesOa007` `MS-Particles2006-07-15/particlesOa009/particlesOa009` `MS-Particles2006-07-15/particlesOa010/particlesOa010` `MS-Particles2006-07-15/particlesOa015/particlesOa015` `MS-Particles2006-07-15/particlesOb010/particlesOb010` `MS-Particles2006-07-15/particlesOb011/particlesOb011` `MS-Particles2006-07-15/particlesOb014/particlesOb014` `MS-Particles2006-07-15/particlesOb016/particlesOb016` `MS-Particles2006-07-15/particlesOb017/particlesOb017` `MS-Particles2006-07-15/particlesOb019/particlesOb019` `MS-Particles2006-07-15/particlesOb020/particlesOb020` `MS-Particles2006-07-15/particlesOb021/particlesOb021` `MS-Particles2006-07-15/particlesOb023/particlesOb023` `MS-Particles2006-07-15/particlesOb024/particlesOb024` `MS-Particles2006-07-15/particlesOb025/particlesOb025` `MS-Particles2006-07-15/particlesOb026/particlesOb026` `MS-Particles2006-07-15/particlesOb027/particlesOb027` `MS-Particles2006-07-15/particlesOb028/particlesOb028` `MS-Particles2006-07-15/particlesOb029/particlesOb029` `MS-Particles2006-07-15/particlesOb030/particlesOb030` `MS-Particles2006-07-15/particlesOb031/particlesOb031` `MS-Particles2006-07-15/particlesOb033/particlesOb033` `MS-Particles2006-07-15/particlesOb034/particlesOb034` `MS-Particles2006-07-15/particlesOb035/particlesOb035` `MS-Particles2006-07-15/particlesOb036/particlesOb036` `MS-Particles2006-07-15/particlesOb037/particlesOb037` `MS-Particles2006-07-15/particlesOb038/particlesOb038` `MS-Particles2006-07-15/particlesOb039/particlesOb039` `MS-Particles2006-07-15/particlesOb040/particlesOb040` `MS-Particles2006-07-15/particlesOb041/particlesOb041` `MS-Particles2006-07-15/particlesOb043/particlesOb043` `MS-Particles2006-07-15/particlesOb044/particlesOb044` `MS-Particles2006-07-15/particlesOb045/particlesOb045` `MS-Particles2006-07-15/particlesOb046/particlesOb046` `MS-Particles2006-07-15/particlesOb049/particlesOb049` `MS-Particles2006-07-15/particlesOb050/particlesOb050` `MS-Particles2006-07-15/particlesOb051/particlesOb051` `MS-Particles2006-07-15/particlesOb058/particlesOb058` `MS-Particles2006-07-15/particlesS002/particlesS002` `MS-Particles2006-07-15/particlesS005/particlesS005` `MS-Particles2006-07-15/particlesS006/particlesS006` `MS-Particles2006-07-15/particlesS008/particlesS008` `MS-Particles2006-07-15/particlesS009/particlesS009` `MS-Particles2006-07-15/particlesS010/particlesS010` `MS-Particles2006-07-15/particlesR006/particlesR006` `MS-Particles2006-07-15/particlesR010/particlesR010` `MS-Particles2006-07-15/particlesR014/particlesR014` `MS-Particles2006-07-15/particlesR018/particlesR018` `MS-Particles2006-07-15/particlesR019/particlesR019` `MS-Particles2006-07-15/particlesR021/particlesR021` `MS-Particles2006-07-15/particlesR023/particlesR023` `MS-Particles2006-07-15/particlesR025/particlesR025` `MS-Particles2006-07-15/particlesR026/particlesR026` `MS-Particles2006-07-15/particlesR027/particlesR027` `MS-Particles2006-07-15/particlesR028/particlesR028` `MS-Particles2006-07-15/particlesR031/particlesR031` `MS-Particles2006-07-15/particlesT002/particlesT002` `MS-Particles2006-07-15/particlesT008/particlesT008` `MS-Particles2006-07-15/particlesT009/particlesT009` `MS-Particles2006-07-15/particlesT010/particlesT010` `MS-Particles2006-07-15/particlesT011/particlesT011` `MS-Particles2006-07-15/particlesQ006/particlesQ006` `MS-Particles2006-07-15/particlesQ012/particlesQ012` `MS-Particles2006-07-15/particlesQ018/particlesQ018` `MS-Particles2006-07-15/particlesQ019/particlesQ019` `MS-Particles2006-07-15/particlesQ021/particlesQ021` `MS-Particles2006-07-15/particlesQ023/particlesQ023` `MS-Particles2006-07-15/particlesQ025/particlesQ025` `MS-Particles2006-07-15/particlesQ026/particlesQ026` `MS-Particles2006-07-15/particlesQ027/particlesQ027` `MS-Particles2006-07-15/particlesQ028/particlesQ028` `MS-Particles2006-07-15/particlesQ031/particlesQ031` `MS-Particles2006-07-15/particlesU001/particlesU001` `MS-Particles2006-07-15/particlesU002/particlesU002` `MS-Particles2006-07-15/particlesU006/particlesU006` `MS-Particles2006-07-15/particlesU008/particlesU008` `MS-Particles2006-07-15/particlesU009/particlesU009` `MS-Particles2006-07-15/particlesV002/particlesV002` `MS-Particles2006-07-15/particlesV005/particlesV005` `MS-Particles2006-07-15/particlesV016/particlesV016` `MS-Particles2006-07-15/particlesV017/particlesV017` `MS-Particles2006-07-15/particlesV018/particlesV018` `MS-Particles2006-07-15/particlesV020/particlesV020` `MS-Particles2006-07-15/particlesW002/particlesW002` `MS-Particles2006-07-15/particlesW005/particlesW005` `MS-Particles2006-07-15/particlesW007/particlesW007` `MS-Particles2006-07-15/particlesW010/particlesW010` `MS-Particles2006-07-15/particlesW012/particlesW012` `MS-Particles2006-07-15/particlesW013/particlesW013` `MS-Particles2006-07-15/particlesW014/particlesW014` `MS-Particles2006-07-15/particlesW015/particlesW015` `MS-Particles2006-07-15/particlesZ023/particlesZ023` `MS-Particles2006-07-15/particlesZ024/particlesZ024` `MS-Particles2006-07-15/particlesZ028/particlesZ028`
- **недоступный schemaLocation считается ошибкой загрузки, а не пропускается** — 17: `MS-Annotations2006-07-15/annotA013/annotA013` `MS-Annotations2006-07-15/annotA014/annotA014` `MS-DataTypes2006-07-15/anyURI_a002_1337/anyURI_a002_1337` `MS-DataTypes2006-07-15/anyURI_a002_1337/anyURI_a002_1337.v` `MS-DataTypes2006-07-15/anyURI_a004_1339/anyURI_a004_1339` `MS-DataTypes2006-07-15/anyURI_a004_1339/anyURI_a004_1339.i` `MS-DataTypes2006-07-15/anyURI_a006_1341/anyURI_a006_1341` `MS-DataTypes2006-07-15/anyURI_a008_1343/anyURI_a008_1343` `MS-DataTypes2006-07-15/anyURI_a009_1344/anyURI_a009_1344` `MS-Schema2006-07-15/schB8/schB8` `MS-Schema2006-07-15/schD7/schD7` `MS-Schema2006-07-15/schD7/schD7.v` `MS-Schema2006-07-15/schD8/schD8` `MS-Schema2006-07-15/schE9/schE9` `MS-Schema2006-07-15/schG8/schG8` `MS-Schema2006-07-15/schG8/schG8.v` `MS-Schema2006-07-15/schH9/schH9`
- **однозначность модели (UPA, cos-nonambig) проверяется частично** — 4: `MS-Additional2006-07-15/addB121/addB121` `MS-Additional2006-07-15/addB153/addB153` `MS-Particles2006-07-15/particlesFb003/particlesFb003` `MS-Particles2006-07-15/particlesZ033_g/particlesZ033_g`
- **ожидание набора расходится со спецификацией или зависит от процессора** — 87: `SType/st_facets00119m/ST_facets00119m` `SType/st_facets00119m/ST_facets00119m1_p` `SType/st_facets00119m/ST_facets00119m1_n` `MS-Additional2006-07-15/addB078/addB078.i` `MS-Additional2006-07-15/isDefault060_2/isDefault060_2.i` `MS-DataTypes2006-07-15/gMonth_enumeration002_203/gMonth_enumeration002_203` `MS-DataTypes2006-07-15/gMonth_maxInclusive002_205/gMonth_maxInclusive002_205` `MS-DataTypes2006-07-15/gMonth_maxExclusive002_208/gMonth_maxExclusive002_208` `MS-DataTypes2006-07-15/gMonth_minInclusive002_210/gMonth_minInclusive002_210` `MS-DataTypes2006-07-15/gMonth_minExclusive002_213/gMonth_minExclusive002_213` `MS-DataTypes2006-07-15/gMonth_pattern001_1274/gMonth_pattern001_1274.v` `MS-DataTypes2006-07-15/gMonth_enumeration001_1275/gMonth_enumeration001_1275` `MS-DataTypes2006-07-15/gMonth_enumeration001_1275/gMonth_enumeration001_1275.i` `MS-DataTypes2006-07-15/gMonth_enumeration002_1276/gMonth_enumeration002_1276` `MS-DataTypes2006-07-15/gMonth_enumeration002_1276/gMonth_enumeration002_1276.v` `MS-DataTypes2006-07-15/gMonth_enumeration003_1277/gMonth_enumeration003_1277` `MS-DataTypes2006-07-15/gMonth_enumeration003_1277/gMonth_enumeration003_1277.i` `MS-DataTypes2006-07-15/gMonth_enumeration004_1278/gMonth_enumeration004_1278` `MS-DataTypes2006-07-15/gMonth_enumeration004_1278/gMonth_enumeration004_1278.v` `MS-DataTypes2006-07-15/gMonth_maxInclusive001_1279/gMonth_maxInclusive001_1279` `MS-DataTypes2006-07-15/gMonth_maxInclusive001_1279/gMonth_maxInclusive001_1279.v` `MS-DataTypes2006-07-15/gMonth_maxInclusive002_1280/gMonth_maxInclusive002_1280` `MS-DataTypes2006-07-15/gMonth_maxInclusive002_1280/gMonth_maxInclusive002_1280.i` `MS-DataTypes2006-07-15/gMonth_maxInclusive003_1281/gMonth_maxInclusive003_1281` `MS-DataTypes2006-07-15/gMonth_maxInclusive003_1281/gMonth_maxInclusive003_1281.v` `MS-DataTypes2006-07-15/gMonth_maxExclusive001_1282/gMonth_maxExclusive001_1282` `MS-DataTypes2006-07-15/gMonth_maxExclusive001_1282/gMonth_maxExclusive001_1282.i` `MS-DataTypes2006-07-15/gMonth_maxExclusive002_1283/gMonth_maxExclusive002_1283` `MS-DataTypes2006-07-15/gMonth_maxExclusive002_1283/gMonth_maxExclusive002_1283.i` `MS-DataTypes2006-07-15/gMonth_maxExclusive003_1284/gMonth_maxExclusive003_1284` `MS-DataTypes2006-07-15/gMonth_maxExclusive003_1284/gMonth_maxExclusive003_1284.v` `MS-DataTypes2006-07-15/gMonth_minInclusive001_1285/gMonth_minInclusive001_1285` `MS-DataTypes2006-07-15/gMonth_minInclusive001_1285/gMonth_minInclusive001_1285.v` `MS-DataTypes2006-07-15/gMonth_minInclusive002_1286/gMonth_minInclusive002_1286` `MS-DataTypes2006-07-15/gMonth_minInclusive002_1286/gMonth_minInclusive002_1286.i` `MS-DataTypes2006-07-15/gMonth_minInclusive003_1287/gMonth_minInclusive003_1287` `MS-DataTypes2006-07-15/gMonth_minInclusive003_1287/gMonth_minInclusive003_1287.v` `MS-DataTypes2006-07-15/gMonth_minInclusive004_1288/gMonth_minInclusive004_1288` `MS-DataTypes2006-07-15/gMonth_minInclusive004_1288/gMonth_minInclusive004_1288.v` `MS-DataTypes2006-07-15/gMonth_minInclusive005_1289/gMonth_minInclusive005_1289` `MS-DataTypes2006-07-15/gMonth_minInclusive005_1289/gMonth_minInclusive005_1289.v` `MS-DataTypes2006-07-15/gMonth_minExclusive001_1290/gMonth_minExclusive001_1290` `MS-DataTypes2006-07-15/gMonth_minExclusive001_1290/gMonth_minExclusive001_1290.i` `MS-DataTypes2006-07-15/gMonth_minExclusive002_1291/gMonth_minExclusive002_1291` `MS-DataTypes2006-07-15/gMonth_minExclusive002_1291/gMonth_minExclusive002_1291.i` `MS-DataTypes2006-07-15/gMonth_minExclusive003_1292/gMonth_minExclusive003_1292` `MS-DataTypes2006-07-15/gMonth_minExclusive003_1292/gMonth_minExclusive003_1292.v` `MS-DataTypes2006-07-15/gMonth_minExclusive004_1293/gMonth_minExclusive004_1293` `MS-DataTypes2006-07-15/gMonth_minExclusive004_1293/gMonth_minExclusive004_1293.v` `MS-DataTypes2006-07-15/gMonth_minExclusive005_1294/gMonth_minExclusive005_1294` `MS-DataTypes2006-07-15/gMonth_minExclusive005_1294/gMonth_minExclusive005_1294.v` `MS-DataTypes2006-07-15/NMTOKENS_minLength001_1464/NMTOKENS_minLength001_1464` `MS-DataTypes2006-07-15/NMTOKENS_minLength001_1464/NMTOKENS_minLength001_1464.v` `MS-DataTypes2006-07-15/NMTOKENS_minLength004_1467/NMTOKENS_minLength004_1467` `MS-DataTypes2006-07-15/NMTOKENS_minLength004_1467/NMTOKENS_minLength004_1467.v` `MS-DataTypes2006-07-15/NMTOKENS_maxLength001_1468/NMTOKENS_maxLength001_1468` `MS-DataTypes2006-07-15/NMTOKENS_maxLength001_1468/NMTOKENS_maxLength001_1468.i` `MS-DataTypes2006-07-15/positiveInteger_maxExclusive001_1834/positiveInteger_maxExclusive001_1834` `MS-DataTypes2006-07-15/positiveInteger_maxExclusive001_1834/positiveInteger_maxExclusive001_1834.i` `MS-DataTypes2006-07-15/positiveInteger_maxExclusive002_1835/positiveInteger_maxExclusive002_1835` `MS-DataTypes2006-07-15/positiveInteger_maxExclusive002_1835/positiveInteger_maxExclusive002_1835.i` `MS-DataTypes2006-07-15/gMonth002_2061/gMonth002_2061.v` `MS-DataTypes2006-07-15/gMonth004_2063/gMonth004_2063.v` `MS-DataTypes2006-07-15/dtZ107447_a_2245/dtZ107447_a_2245.i` `MS-Element2006-07-15/elemE002/elemE002` `MS-Element2006-07-15/elemE003/elemE003` `MS-Element2006-07-15/elemE004/elemE004` `MS-Element2006-07-15/elemE005/elemE005` `MS-Errata102006-07-15/errE006/errE006.v` `MS-ModelGroups2006-07-15/mgO013/mgO013` `MS-ModelGroups2006-07-15/mgO013/mgO013.i` `MS-Particles2006-07-15/particlesIg003/particlesIg003.v` `MS-Particles2006-07-15/particlesZ001/particlesZ001.i` `MS-Particles2006-07-15/particlesZ036_b1/particlesZ036_b1.i` `MS-Particles2006-07-15/particlesZ036_b2/particlesZ036_b2.i` `MS-Regex2006-07-15/reDG7/reDG7.v` `MS-Regex2006-07-15/reZ003v/reZ003v.v` `MS-Schema2006-07-15/schA7/schA7.i` `MS-SimpleType2006-07-15/stE075/stE075` `MS-SimpleType2006-07-15/stE075/stE075.i` `MS-SimpleType2006-07-15/stE096/stE096` `MS-SimpleType2006-07-15/stE096/stE096.v` `MS-SimpleType2006-07-15/stE097/stE097` `MS-SimpleType2006-07-15/stE097/stE097.i` `MS-SimpleType2006-07-15/ste110/ste110` `MS-SimpleType2006-07-15/ste110/ste110.i` `MS-SimpleType2006-07-15/stZ043/stZ043.v`
- **правило XSD 1.0, отменённое в XSD 1.1, не применяется: «Берёста»** — 7: `ElemDecl/valueconstraint01001m2/valueConstraint01001m2` `ElemDecl/valueconstraint01001m3/valueConstraint01001m3` `ElemDecl/valueconstraint01001m5/valueConstraint01001m5` `ElemDecl/valueconstraint01001m6/valueConstraint01001m6` `MGroup/particles00104m1/particles00104m1` `MS-Attribute2006-07-15/attZ013a/attZ013a` `MS-Attribute2006-07-15/attZ013b/attZ013b`
- **схемы с targetNamespace XML Schema (схема для схем) не загружаются** — 3: `MS-Additional2006-07-15/addB064/addB064` `MS-Additional2006-07-15/addB071/addB071` `MS-Additional2006-07-15/addD003/addD003`
- **циклы через xs:redefine (A переопределяет B, B переопределяет или включает A)** — 3: `MS-Schema2006-07-15/schU1/schU1` `MS-Schema2006-07-15/schU4/schU4.i` `MS-Schema2006-07-15/schU5/schU5.i`

## Расхождения

### MS-Additional2006-07-15 (14)

- `MS-Additional2006-07-15/addB063/addB063.i` (instanceTest invalid; msData/additional/test72702.xml) «TEST :Adhoc XSD: : 72702 - test using or validating a not-wellformed XSD» — схема по xsi:schemaLocation не загрузилась: [PARSE_ERROR] строка 16, столбец 13: текст вне корневого элемента недопустим
- `MS-Additional2006-07-15/addB095/addB095` (schemaTest invalid; msData/additional/addB095.xsd) «TEST :Adhoc XSD: : id="60947" description="xsd: particle(s) under model group 'all' cannot have maxOccurs > 1, this is not enforced when there are other sibling» — ошибочная схема принята
- `MS-Additional2006-07-15/addB120/addB120.i` (instanceTest invalid; msData/additional/test73456.xml) «TEST :Adhoc XSD: : id="73456" description="xsd: test validating an XML with invalid XSD."» — схема по xsi:schemaLocation не загрузилась: [SCHEMA_ERROR] схема, строка 7: xs:attribute не допускается внутри xs:sequence
- `MS-Additional2006-07-15/addB124/addB124.i` (instanceTest invalid; msData/additional/test79253.xml) «TEST :Adhoc XSD: : id="79253" description="XSD: validating an XML with a not welform XSD?"» — схема по xsi:schemaLocation не загрузилась: [PARSE_ERROR] строка 236, столбец 5: ожидался </xsd:whitespace>, найден </xsd:restriction>
- `MS-Additional2006-07-15/addB138/addB138.i` (instanceTest invalid; msData/additional/test84002_a.xml) «TEST :Adhoc XSD: : id="84002" description="validating an XSD with empty value in a nsmespace declaration, xmlns=''"» — схема по xsi:schemaLocation не загрузилась: [NAMESPACE_ERROR] строка 2, столбец 1: префикс "f" нельзя связать с пустым URI
- `MS-Additional2006-07-15/addB139/addB139.i` (instanceTest invalid; msData/additional/test84002_b.xml) «TEST :Adhoc XSD: : id="84002" description="validating an XSD with empty value in a nsmespace declaration, xmlns=''"» — схема по xsi:schemaLocation не загрузилась: [NAMESPACE_ERROR] строка 2, столбец 1: префикс "f" нельзя связать с пустым URI
- `MS-Additional2006-07-15/addB156/addB156.i` (instanceTest invalid; msData/additional/test93490_2.xml) «TEST :Adhoc XSD: : id="93490" description="test schema location or inline schema seen after item from schema target namespace seen"» — невалидный экземпляр принят
- `MS-Additional2006-07-15/addB158/addB158.i` (instanceTest invalid; msData/additional/test93490_4.xml) «TEST :Adhoc XSD: : id="93490" description="test schema location or inline schema seen after item from schema target namespace seen"» — невалидный экземпляр принят
- `MS-Additional2006-07-15/addB159/addB159.i` (instanceTest invalid; msData/additional/test93490_5.xml) «TEST :Adhoc XSD: : id="93490" description="test schema location or inline schema seen after item from schema target namespace seen"» — невалидный экземпляр принят
- `MS-Additional2006-07-15/addB161/addB161.i` (instanceTest invalid; msData/additional/test93490_7.xml) «TEST :Adhoc XSD: : id="93490" description="test schema location or inline schema seen after item from schema target namespace seen"» — невалидный экземпляр принят
- `MS-Additional2006-07-15/addB162/addB162.i` (instanceTest invalid; msData/additional/test93490_8.xml) «TEST :Adhoc XSD: : id="93490" description="test schema location or inline schema seen after item from schema target namespace seen"» — невалидный экземпляр принят
- `MS-Additional2006-07-15/addB164/addB164.i` (instanceTest invalid; msData/additional/test93490_10.xml) «TEST :Adhoc XSD: : id="93490" description="test schema location or inline schema seen after item from schema target namespace seen"» — невалидный экземпляр принят
- `MS-Additional2006-07-15/addB166/addB166.i` (instanceTest invalid; msData/additional/test93490_12.xml) «TEST :Adhoc XSD: : id="93490" description="test schema location or inline schema seen after item from schema target namespace seen"» — невалидный экземпляр принят
- `MS-Additional2006-07-15/addB167/addB167.i` (instanceTest invalid; msData/additional/test93490_13.xml) «TEST :Adhoc XSD: : id="93490" description="test schema location or inline schema seen after item from schema target namespace seen"» — невалидный экземпляр принят

### MS-Annotations2006-07-15 (1)

- `MS-Annotations2006-07-15/annotF001/annotF001` (schemaTest invalid; msData/annotations/annotF001.xsd) «TEST :Annotation Tests : Annotation with documentation source="http://foo.com" xml:lang=""» — ошибочная схема принята

### MS-ComplexType2006-07-15 (1)

- `MS-ComplexType2006-07-15/ctM004/ctM004` (schemaTest invalid; msData/complexType/ctM004.xsd) «TEST :Syntax Checking for top level complexType Declaration : two attributes with different names both have types derived from ID» — ошибочная схема принята

### MS-Element2006-07-15 (2)

- `MS-Element2006-07-15/elemZ032a/elemZ032a` (schemaTest invalid; msData/element/elemZ032a.xsd) «TEST :3.3.2 XML Representation of Element Declaration Schema Components : XSD: attribute and element declarations can not have a value constraint if it type is» — ошибочная схема принята
- `MS-Element2006-07-15/elemZ032b/elemZ032b` (schemaTest invalid; msData/element/elemZ032b.xsd) «TEST :3.3.2 XML Representation of Element Declaration Schema Components : XSD: attribute and element declarations can not have a value constraint if it type is» — ошибочная схема принята

### MS-Group2006-07-15 (1)

- `MS-Group2006-07-15/groupH021v/groupH021v` (schemaTest invalid; msData/group/groupH021.xsd) «TEST :Syntax Checking (id, ref) : parent is restriction: elements in instant XML=3, maxOccurs=unbounded» — ошибочная схема принята

### MS-ModelGroups2006-07-15 (3)

- `MS-ModelGroups2006-07-15/mgA016/mgA016` (schemaTest invalid; msData/modelGroups/mgA016.xsd) «TEST :model groups (ALL) : all: with parent extension» — ошибочная схема принята
- `MS-ModelGroups2006-07-15/mgO001/mgO001` (schemaTest invalid; msData/modelGroups/mgO001.xsd) «TEST :model groups (ALL) : all has particle with minOccurs=maxOccur = 0» — ошибочная схема принята
- `MS-ModelGroups2006-07-15/mgO018/mgO018` (schemaTest invalid; msData/modelGroups/mgO018.xsd) «TEST :model groups (ALL) : 'all', appear under 'complexType' has minOccurs=0, maxOccurs=0» — ошибочная схема принята

### MS-Schema2006-07-15 (2)

- `MS-Schema2006-07-15/schA2/schA2.i` (instanceTest invalid; msData/schema/schA2.xml) «TEST :schema collection and schema location : Schema Collection:(A,a.xsd), SchemaLocation: (A,b.xsd), NoNSSchemaLocation:, expected: the xml instance must confo» — невалидный экземпляр принят
- `MS-Schema2006-07-15/schA5/schA5.i` (instanceTest invalid; msData/schema/schA5.xml) «TEST :schema collection and schema location : Schema Collection:(A,a.xsd) (B, b.xsd), SchemaLocation:(B,a.xsd), NoNSSchemaLocation:, xmlinstance should conform» — невалидный экземпляр принят
