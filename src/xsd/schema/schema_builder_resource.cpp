#include "xsd/internal/schema_builder.hpp"
#include "parser/resource_resolver.hpp"
#include "parser/xml_parser.hpp"
#include "i18n/i18n.hpp"
#include <cwchar>

namespace beresta::xsd::detail
{
    // Не меняем регистр URI пользователя. Для файлов сверяем идентичность на диске.
    // Preserve arbitrary URI case. Only compare disk identities for file resources.
    static bool sameResource(const SchemaLoadOptions& options, const std::string& uri, const std::string& candidate)
    {
        if (uri == candidate) return true;
        if (dynamic_cast<FileResourceResolver*>(options.resolver) && !candidate.empty())
        {
            const auto path = std::filesystem::u8path(uri);
            const auto known = std::filesystem::u8path(candidate);
            std::error_code ec;
            // Относительные ссылки в одной схеме могут иметь разные базы.
            // Relative references in the same schema can have different bases.
            if (path.parent_path() != known.parent_path())
            {
#ifdef _WIN32
                if (_wcsicmp(path.parent_path().c_str(), known.parent_path().c_str()) != 0) return false;
                if (!std::filesystem::equivalent(path.parent_path(), known.parent_path(), ec)) return false;
#else
                return false;
#endif
            }
            return std::filesystem::equivalent(path, known, ec);
        }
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
