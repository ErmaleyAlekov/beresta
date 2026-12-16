#include "suites/test_suites.hpp"
#include "support/parse_helpers.hpp"

namespace
{
    // Проверки при связывании документов. / Schema component linking.
    void testComponentNames()
    {
        const char* invalid[] = {
            "<xs:import/>",
            "<xs:simpleType name='t'><xs:restriction base='xs:string'/></xs:simpleType><xs:complexType name='t'/>",
            "<xs:simpleType name='s'><xs:restriction base='xs:NOTATION'>"
            "<xs:enumeration value='jpeg'/></xs:restriction></xs:simpleType>",
            "<xs:simpleType name='s'><xs:list itemType='xs:NMTOKENS'/></xs:simpleType>"
        };
        for (auto body : invalid)
            TEST_ASSERT_THROWS(support::schemaFromBody(body), beresta::DomException);
    }

    // Уникальность позиции и согласованность объявлений. / UPA and declaration consistency.
    void testCompetingParticles()
    {
        TEST_ASSERT_THROWS(support::schemaFromBody(
            "<xs:complexType name='t'><xs:choice><xs:element name='e'/><xs:element name='e'/>"
            "</xs:choice></xs:complexType>"), beresta::DomException);
        TEST_ASSERT_THROWS(support::schemaFromBody(
            "<xs:complexType name='t'><xs:sequence><xs:element name='e' type='xs:int'/>"
            "<xs:element name='e' type='xs:string'/></xs:sequence></xs:complexType>"), beresta::DomException);
        TEST_ASSERT(support::schemaFromBody(
            "<xs:complexType name='t'><xs:sequence><xs:element name='e' type='xs:int' minOccurs='0' maxOccurs='0'/>"
            "<xs:element name='e' type='xs:string'/></xs:sequence></xs:complexType>") != nullptr);
        TEST_ASSERT(support::schemaFromBody(
            "<xs:complexType name='t'><xs:choice><xs:element name='e'/><xs:any/></xs:choice></xs:complexType>") != nullptr);
    }

    // Общие группы, фиксированные значения и обязательность. / Shared groups, fixed values and required uses.
    void testAttributeInheritance()
    {
        TEST_ASSERT(support::schemaFromBody(
            "<xs:attributeGroup name='a'><xs:attribute name='x'/></xs:attributeGroup>"
            "<xs:attributeGroup name='b'><xs:attributeGroup ref='a'/></xs:attributeGroup>"
            "<xs:complexType name='t'><xs:attributeGroup ref='a'/><xs:attributeGroup ref='b'/></xs:complexType>"
            "<xs:complexType name='u'><xs:complexContent><xs:extension base='t'>"
            "<xs:attribute name='x' use='prohibited'/></xs:extension></xs:complexContent></xs:complexType>"
            "<xs:complexType name='v'><xs:complexContent><xs:extension base='u'>"
            "<xs:attributeGroup ref='a'/></xs:extension></xs:complexContent></xs:complexType>") != nullptr);
        TEST_ASSERT_THROWS(support::schemaFromBody(
            "<xs:complexType name='b'><xs:attribute name='x' use='required'/></xs:complexType>"
            "<xs:complexType name='d'><xs:complexContent><xs:restriction base='b'>"
            "<xs:attribute name='x'/></xs:restriction></xs:complexContent></xs:complexType>"), beresta::DomException);
        TEST_ASSERT_THROWS(support::schemaFromBody(
            "<xs:attribute name='x' fixed='a'/><xs:complexType name='t'><xs:attribute ref='x' fixed='b'/>"
            "</xs:complexType>"), beresta::DomException);
    }
}

namespace suites
{
    void registerXsdComponentRulesTests(test::TestRunner& runner)
    {
        runner.add("XSD: связывание глобальных компонентов", testComponentNames);
        runner.add("XSD: однозначность модели и типы элементов", testCompetingParticles);
        runner.add("XSD: наследование атрибутов", testAttributeInheritance);
    }
}
