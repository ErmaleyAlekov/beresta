#include "xsd/internal/schema_builder.hpp"
#include "parser/resource_resolver.hpp"
#include "parser/xml_parser.hpp"
#include "i18n/i18n.hpp"

namespace beresta::xsd::detail
{
    // Не меняем регистр URI пользователя. Для файлов сверяем идентичность на диске.
    // Preserve arbitrary URI case. Only compare disk identities for file resources.
    static bool sameResource(const SchemaLoadOptions& options, const std::string& uri, const std::string& candidate)
    {
        if (uri == candidate) return true;
#ifdef _WIN32
        if (dynamic_cast<FileResourceResolver*>(options.resolver) && !candidate.empty())
        {
            std::error_code ec;
            return std::filesystem::equivalent(std::filesystem::u8path(uri), std::filesystem::u8path(candidate), ec);
        }
#else
        (void)options;
#endif
        return false;
    }

    // Сверяем namespace на каждом ребре, в том числе в циклах и повторных импортах.
    // Verify the namespace on every edge, including cycles and repeated imports.
    std::string SchemaBuilder::registerResource(const Element& directive, const SchemaSource& source,
        const Resource& resource, const std::string& expected)
    {
        bool include = !isSchemaElement(directive, "import");
        for (const auto& known : _sources)
        {
            if (known.targetNamespace != expected || !sameResource(_options, resource.uri, known.baseUri)) continue;
            if (include || attributeOr(*known.root, "targetNamespace", "") == expected)
                return known.baseUri;
        }
        ParserOptions options;
        options.trackLocations = true;
        _loaded.push_back(std::make_unique<Document>(XmlParser(options).parse(resource.content)));
        const Element* root = _loaded.back()->getRoot();
        if (!root || !isSchemaElement(*root, "schema"))
            fail(directive, i18n::format(i18n::Message::SCHEMA_NOT_A_SCHEMA, {resource.uri}));
        if (attributeOr(*root, "targetNamespace", include ? expected : "") != expected)
            fail(directive, i18n::format(i18n::Message::SCHEMA_INVALID_ATTRIBUTE, {"targetNamespace", expected}));
        _loadedBy[resource.uri] = source.baseUri;
        addDocument(*root, resource.uri, include ? expected : "");
        return resource.uri;
    }
}
