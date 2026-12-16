#include "beresta.hpp"
#include "xsts/case_runner.hpp"

#include <iostream>

// Заданный комплект схем без повторного подбора из экземпляра.
// Validate against the supplied schema set without rediscovering hints.
int main(int argc, char** argv)
{
    if (argc < 4) return 2;
    std::vector<std::filesystem::path> files;
    for (int i = 3; i < argc; ++i)
        files.push_back(std::filesystem::absolute(argv[i]));
    auto result = xsts::loadSchema(files, std::filesystem::absolute(argv[1]));
    if (result.unexpected) return 3;
    if (result.rejected)
    {
        std::cout << "no-schema\t" << result.message;
        return 0;
    }
    beresta::FileResourceResolver resolver(argv[1]);
    beresta::ParserOptions options;
    options.preserveWhitespaceText = options.coalesceCData = options.loadExternalDtd = true;
    options.resolver = &resolver;
    auto xml = beresta::XmlParser(options).parseFile(argv[2]);
    for (const auto& diagnostic : beresta::xsd::SchemaValidator(result.schema).validate(xml))
        if (diagnostic.severity != beresta::ErrorSeverity::WARNING)
        {
            std::cout << "invalid\t" << diagnostic.message;
            return 0;
        }
    std::cout << "valid\t";
}
