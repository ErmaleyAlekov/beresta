#include "suites/test_suites.hpp"
#include "support/dom_helpers.hpp"

namespace
{
    // Оба пути должны внести свои объявления. / Both paths must contribute declarations.
    void verifySchemaBases(const std::filesystem::path& root, const std::string& start, const std::string& file)
    {
        beresta::FileResourceResolver resolver(root);
        beresta::xsd::SchemaLoadOptions options;
        options.resolver = &resolver;
        support::writeTestFile(root / "main.xsd", start + "<xs:include schemaLocation='" + file +
            "'/><xs:include schemaLocation='other/" + file + "'/></xs:schema>");
        beresta::xsd::SchemaValidator validator(beresta::xsd::Schema::fromFile(root / "main.xsd", options));
        TEST_ASSERT(validator.isValid(beresta::XmlParser().parse("<first/>")));
        TEST_ASSERT(validator.isValid(beresta::XmlParser().parse("<second/>")));
    }

    // Содержимое общее, но вложенные пути считаются от разных каталогов.
    // Shared content resolves its nested references against distinct directories.
    void testSchemaBaseDirectories()
    {
        const support::TestDirectory temporary("xsd_bases");
        const auto& root = temporary.path;
        std::filesystem::create_directory(root / "other");
        const std::string start = "<xs:schema xmlns:xs='http://www.w3.org/2001/XMLSchema'>";
        support::writeTestFile(root / "wrapper.xsd", start + "<xs:include schemaLocation='types.xsd'/></xs:schema>");
        const auto alias = root / "other" / "wrapper.xsd";
        std::error_code error;
        std::filesystem::create_symlink("../wrapper.xsd", alias, error);
        if (error) std::filesystem::create_hard_link(root / "wrapper.xsd", alias);
        support::writeTestFile(root / "types.xsd", start + "<xs:element name='first'/></xs:schema>");
        support::writeTestFile(root / "other" / "types.xsd", start + "<xs:element name='second'/></xs:schema>");
        verifySchemaBases(root, start, "wrapper.xsd");
        std::filesystem::create_directory(root / "base");
        std::filesystem::create_directory_symlink("../base", root / "other" / "base", error);
        if (error) return;
        support::writeTestFile(root / "base" / "nested.xsd", start + "<xs:include schemaLocation='../types.xsd'/></xs:schema>");
        verifySchemaBases(root, start, "base/nested.xsd");
    }

}

namespace suites
{
    // Проверки базовых путей. / Base path checks.
    void registerSchemaBaseTests(test::TestRunner& runner)
    {
        runner.add("XSD: разные базовые каталоги одной схемы", testSchemaBaseDirectories);
    }
}
