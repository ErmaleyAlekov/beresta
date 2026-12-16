#include "suites/test_suites.hpp"
#include "support/parse_helpers.hpp"

namespace
{
    // Позиции, обязательные части и текст. / Order, required parts and text.
    void testContentModels()
    {
        const char* const invalid[] = {
            "<xs:complexType name='t'><xs:attribute name='a'/><xs:sequence/></xs:complexType>",
            "<xs:complexType name='t'><xs:choice/><xs:sequence/></xs:complexType>",
            "<xs:complexType name='t'><xs:simpleContent><xs:extension base='xs:string'/>"
            "</xs:simpleContent><xs:attribute name='a'/></xs:complexType>",
            "<xs:simpleType name='s'/>",
            "<xs:simpleType name='s'><xs:list itemType='xs:int'><xs:simpleType>"
            "<xs:restriction base='xs:string'/></xs:simpleType></xs:list></xs:simpleType>",
            "<xs:simpleType name='s'><xs:restriction base='xs:int'><xs:simpleType>"
            "<xs:restriction base='xs:int'/></xs:simpleType></xs:restriction></xs:simpleType>",
            "<xs:element name='e'><xs:key name='k'><xs:field xpath='.'/></xs:key></xs:element>",
            "<xs:element name='e'><xs:key name='k'><xs:selector xpath='.'/></xs:key></xs:element>",
            "<xs:notation name='n' public='p'>text</xs:notation>",
            "<xs:complexType name='t'><![CDATA[bad]]></xs:complexType>",
            "<xs:element name='e'/><xs:import namespace='urn:late'/>",
            "<xs:element name='e'><other xmlns='urn:foreign'/></xs:element>"
        };
        for (auto body : invalid)
            TEST_ASSERT_THROWS(support::schemaFromBody(body), beresta::DomException);
    }

    // Контекст и лексика атрибутов. / Attribute context and lexical space.
    void testAttributeRules()
    {
        const char* const invalid[] = {
            "<xs:element name='e' xs:type='xs:int'/>",
            "<xs:element name='e' nullable='true'/>",
            "<xs:element name='e'><xs:complexType name='bad'/></xs:element>",
            "<xs:complexType name='t'><xs:attribute name='a' form='typo'/></xs:complexType>",
            "<xs:complexType name='t'><xs:anyAttribute minOccurs='1'/></xs:complexType>",
            "<xs:complexType name='t'><xs:anyAttribute namespace='##any' notNamespace='urn:z'/></xs:complexType>",
            "<xs:complexType name='t'><xs:anyAttribute notQName='##definedSibling'/></xs:complexType>",
            "<xs:complexType name='t'><xs:sequence><xs:element ref='e' type='xs:int'/></xs:sequence></xs:complexType>",
            "<xs:element name='e'><xs:key name='bad:name'><xs:selector xpath='.'/>"
            "<xs:field xpath='.'/></xs:key></xs:element>",
            "<xs:annotation><xs:documentation xml:lang='bad_lang'/></xs:annotation>",
            "<xs:element name='e' block='list'/>",
            "<xs:include/>"
        };
        for (auto body : invalid)
            TEST_ASSERT_THROWS(support::schemaFromBody(body), beresta::DomException);
    }

    // Селектор и поле используют разные грамматики. / Selector and field grammars differ.
    void testIdentityGrammar()
    {
        auto schema = [](const std::string& selector, const std::string& field) {
            return support::schemaFromBody("<xs:element name='e'><xs:key name='k' xmlns:p='urn:k'>"
                "<xs:selector xpath='" + selector + "'/><xs:field xpath='" + field +
                "'/></xs:key></xs:element>");
        };
        TEST_ASSERT(schema(".//p:* | child::p:item", "p:x/@id | attribute::p:id") != nullptr);
        for (auto path : {"/e", "x//y", "x[1]", "self::*", "a|", "bad:item", "@id/a"})
            TEST_ASSERT_THROWS(schema(".", path), beresta::DomException);
        TEST_ASSERT_THROWS(schema("@id", "."), beresta::DomException);
    }

    // Свободное содержимое и расширения 1.1. / Open payloads and 1.1 extensions.
    void testGrammarExtensions()
    {
        TEST_ASSERT(support::schemaFromBody(
            "<xs:annotation><xs:appinfo xml:lang='en'><xs:element typo='kept'/></xs:appinfo>"
            "<xs:documentation xml:lang='ru'>Текст <b xmlns='urn:html'/></xs:documentation></xs:annotation>"
            "<xs:complexType xmlns:ext='urn:ext' ext:hint='x' name='t'>"
            "<xs:all><xs:any namespace='##other' minOccurs='0'/></xs:all>"
            "<xs:assert test='true()'/></xs:complexType>") != nullptr);
        TEST_ASSERT(support::schemaFromBody(
            "<xs:attribute name='a'/><xs:element name='e' xml:lang='en'/>"
            "<xs:complexType name='t'><xs:attribute ref='a' inheritable='true'/></xs:complexType>") != nullptr);
        TEST_ASSERT(support::schemaFromBody(
            "<xs:complexType name='t'><xs:openContent mode=' none '/>"
            "<xs:anyAttribute namespace='##targetNamespace'/></xs:complexType>") != nullptr);
        TEST_ASSERT(support::schemaFromBody(
            "<xs:complexType name='t' xmlns:vc='http://www.w3.org/2007/XMLSchema-versioning'>"
            "<xs:sequence/><xs:choice vc:minVersion='2.0' bad='excluded'/>"
            "<xs:element vc:maxVersion='1.1'/></xs:complexType>") != nullptr);
    }
}

namespace suites
{
    void registerXsdGrammarTests(test::TestRunner& runner)
    {
        runner.add("XSD: модель содержимого схемы", testContentModels);
        runner.add("XSD: грамматика selector и field", testIdentityGrammar);
        runner.add("XSD: допустимость атрибутов схемы", testAttributeRules);
        runner.add("XSD: расширения 1.1 и содержимое аннотаций", testGrammarExtensions);
    }
}
